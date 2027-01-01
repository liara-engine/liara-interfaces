/**
 * @file abi_oracle.c
 * @brief Exposes `liara_version_provides` to the documentation pipeline.
 *
 * The shared navbar shows, for every module version, whether it is
 * compatible with a given ABI version.
 *
 * Build (from a configured liara-interfaces tree):
 *     cc -std=c11 -I include -o abi-oracle tools/abi-oracle/abi_oracle.c
 *
 * Usage:
 *     abi-oracle < pairs.txt
 *     abi-oracle --self-test
 *
 * Input is one pair per line, `provided required`, each `major.minor.patch`
 * or `major.minor.patch-alpha.N`:
 *
 *     1.2.3 1.2.0
 *     0.0.5 0.1.0
 *     2.0.0-alpha.1 2.0.0
 *
 * Output echoes the pair and appends the verdict, so the caller never has
 * to assume the ordering held:
 *
 *     1.2.3 1.2.0 COMPATIBLE
 *     0.0.5 0.1.0 INCOMPATIBLE
 *     2.0.0-alpha.1 2.0.0 INCOMPATIBLE
 *
 * A malformed line yields `<line> ERROR` on stdout and sets the exit
 * status to 1 once every line has been processed. Failing at the end
 * rather than on the first bad line means a caller batching a hundred
 * pairs learns about all of them at once.
 */

#include <liara/abi_version.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "liara/result.h"
#include "liara/version.h"

enum { LIARA_LINE_MAX_LENGTH = 256 };

/** A version as the negotiation takes it: the packed word, and the alpha number it has no room for. */
typedef struct liara_oracle_version {
    uint32_t version;
    uint32_t prerelease;
} liara_oracle_version_t;

static const char* liara_verdict_name(const liara_version_compat_t compat) {
    switch (compat) {
        case LIARA_VERSION_COMPAT_EXACT: return "EXACT";
        case LIARA_VERSION_COMPAT_COMPATIBLE: return "COMPATIBLE";
        case LIARA_VERSION_COMPAT_INCOMPATIBLE: return "INCOMPATIBLE";
        default: return "UNKNOWN";
    }
}

/**
 * @brief Parses `major.minor.patch`, with an optional `-alpha.N`.
 *
 * Uses the checked constructor rather than the unsafe macro: input reaches
 * this program from a JSON manifest that nothing in the build validates
 * against the field widths, so a component wide enough to overflow its
 * field has to be rejected rather than silently truncated into a
 * neighbouring one. `alpha` is the only channel, and its number starts at 1:
 * a 0 would read as the final version.
 *
 * @param[in]  text Null-terminated version.
 * @param[out] out  Receives the version on success.
 * @return Non-zero on success, zero when the text is malformed or a
 *         component does not fit its field.
 */
static int liara_parse_version(const char* const text, liara_oracle_version_t* const out) {
    unsigned int major = 0U;
    unsigned int minor = 0U;
    unsigned int patch = 0U;
    unsigned int prerelease = 0U;
    char trailing = '\0';

    // NOLINTBEGIN(cert-err34-c, bugprone-unchecked-string-to-number-conversion)
    // sscanf returns the number of successfully matched and assigned input items: 3 for a final version, 4 for an
    // alpha. `trailing` catches whatever follows, so any other count is malformed input.
    if (strchr(text, '-') == NULL) {
        if (sscanf(text, "%u.%u.%u%c", &major, &minor, &patch, &trailing) != 3) { return 0; }
    }
    else if (sscanf(text, "%u.%u.%u-alpha.%u%c", &major, &minor, &patch, &prerelease, &trailing) != 4
             || prerelease == 0U) {
        return 0;
    }
    // NOLINTEND(cert-err34-c, bugprone-unchecked-string-to-number-conversion)

    out->prerelease = prerelease;
    return liara_try_make_version(major, minor, patch, &out->version) == LIARA_RESULT_SUCCESS;
}

static liara_version_compat_t liara_verdict(const liara_oracle_version_t provided,
                                            const liara_oracle_version_t required) {
    return liara_version_provides_prerelease(
        provided.version, provided.prerelease, required.version, required.prerelease);
}

/**
 * @brief Checks the oracle against the pairs ADR 0005 and ADR 0020 call out by name.
 *
 * The two disputed pairs are the reason the rule was written down at all:
 * the header and `INTERFACES.md` once disagreed about which side the
 * 0.0.x test applied to. Asserting them here means a future change to the
 * rule cannot pass through this program unnoticed.
 *
 * @return Zero when every case matches, one otherwise.
 */
static int liara_self_test(void) {
    const struct {
        const char* provided;
        const char* required;
        liara_version_compat_t expected;
        const char* why;
    } cases[] = {
        {        .provided = "1.2.3",.required = "1.2.3",.expected = LIARA_VERSION_COMPAT_EXACT,.why = "identical"                                      },
        {        .provided = "1.3.0",
         .required = "1.2.0",
         .expected = LIARA_VERSION_COMPAT_COMPATIBLE,
         .why = "newer minor satisfies older"            },
        {        .provided = "1.2.9",
         .required = "1.2.0",
         .expected = LIARA_VERSION_COMPAT_COMPATIBLE,
         .why = "patch is not significant"               },
        {        .provided = "1.1.0",
         .required = "1.2.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "older minor, no partial state"          },
        {        .provided = "2.0.0",
         .required = "1.0.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "major mismatch"                         },
        {        .provided = "1.0.0",
         .required = "2.0.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "major mismatch, reversed"               },
        {        .provided = "0.0.5",
         .required = "0.0.5",
         .expected = LIARA_VERSION_COMPAT_EXACT,
         .why = "0.0.x equal to itself"                  },
        {        .provided = "0.0.5",
         .required = "0.0.6",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "0.0.x demands exact equality"           },
        {        .provided = "0.0.5",
         .required = "0.1.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "ADR 0005 disputed pair, provided 0.0.x" },
        {        .provided = "0.1.0",
         .required = "0.0.5",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "ADR 0005 disputed pair, required 0.0.x" },
        {        .provided = "0.4.0",
         .required = "0.3.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "0.x: a newer minor is breaking"         },
        {        .provided = "0.3.0",
         .required = "0.4.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "0.x: an older minor is breaking too"    },
        {        .provided = "0.3.2",
         .required = "0.3.1",
         .expected = LIARA_VERSION_COMPAT_COMPATIBLE,
         .why = "0.x: a newer patch only adds"           },
        {        .provided = "0.3.0",
         .required = "0.3.1",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "0.x: an older patch may lack a function"},
        {.provided = "2.0.0-alpha.1",
         .required = "2.0.0-alpha.1",
         .expected = LIARA_VERSION_COMPAT_EXACT,
         .why = "an alpha equals itself"                 },
        {.provided = "2.0.0-alpha.2",
         .required = "2.0.0-alpha.1",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "two alphas of one version"              },
        {        .provided = "2.0.0",
         .required = "2.0.0-alpha.1",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "a final version is not its alpha"       },
        {.provided = "2.1.0-alpha.1",
         .required = "2.0.0",
         .expected = LIARA_VERSION_COMPAT_INCOMPATIBLE,
         .why = "a newer minor does not excuse an alpha" },
    };

    int failures = 0;
    for (size_t i = 0U; i < (sizeof cases / sizeof cases[0]); ++i) {
        liara_oracle_version_t provided = {0U, 0U};
        liara_oracle_version_t required = {0U, 0U};

        if (!liara_parse_version(cases[i].provided, &provided) || !liara_parse_version(cases[i].required, &required)) {
            (void)fprintf(stderr, "FAIL  %s -> %s : unparseable\n", cases[i].provided, cases[i].required);
            ++failures;
            continue;
        }

        const liara_version_compat_t actual = liara_verdict(provided, required);
        if (actual != cases[i].expected) {
            (void)fprintf(stderr,
                          "FAIL  %s -> %s : expected %s, got %s (%s)\n",
                          cases[i].provided,
                          cases[i].required,
                          liara_verdict_name(cases[i].expected),
                          liara_verdict_name(actual),
                          cases[i].why);
            ++failures;
        }
    }

    const char* const malformed[] = {"2.0", "2.0.0-alpha", "2.0.0-alpha.0", "2.0.0-beta.1", "2.0.0-alpha.1x", "2.0.0x"};
    for (size_t i = 0U; i < (sizeof malformed / sizeof malformed[0]); ++i) {
        liara_oracle_version_t ignored = {0U, 0U};
        if (liara_parse_version(malformed[i], &ignored)) {
            (void)fprintf(stderr, "FAIL  %s : accepted, and it is not a version\n", malformed[i]);
            ++failures;
        }
    }

    (void)fprintf(stderr,
                  "abi-oracle self-test: %zu cases, %d failures\n",
                  (sizeof cases / sizeof cases[0]) + (sizeof malformed / sizeof malformed[0]),
                  failures);
    return failures == 0 ? 0 : 1;
}

int main(const int argc, char* const argv[]) {
    if (argc > 1 && strcmp(argv[1], "--self-test") == 0) { return liara_self_test(); }
    if (argc > 1) {
        (void)fprintf(stderr, "usage: %s [--self-test] < pairs\n", argv[0]);
        return 2;
    }

    char line[LIARA_LINE_MAX_LENGTH];
    int malformed = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        char* const line_end = strpbrk(line, "\r\n");
        if (line_end != NULL) { *line_end = '\0'; }
        if (line[0] == '\0' || line[0] == '#') { continue; }

        char left[LIARA_LINE_MAX_LENGTH];
        char right[LIARA_LINE_MAX_LENGTH];
        liara_oracle_version_t provided = {0U, 0U};
        liara_oracle_version_t required = {0U, 0U};

        if (sscanf(line, "%255s %255s", left, right) != 2 || !liara_parse_version(left, &provided)
            || !liara_parse_version(right, &required)) {
            (void)printf("%s ERROR\n", line);
            malformed = 1;
            continue;
        }

        (void)printf("%s %s %s\n", left, right, liara_verdict_name(liara_verdict(provided, required)));
    }

    return malformed;
}
