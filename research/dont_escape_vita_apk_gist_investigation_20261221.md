# APK JSON / PsVitaHomebrew GitHub lead

**Date recorded:** 2026-12-21  
**Status:** Lead identified; relationship to the APK not yet independently verified.

## Discovery

During inspection of an APK's JSON file, the following raw GitHub Gist URL was found:

- https://gist.githubusercontent.com/PsVitaHomebrew/78d0f7e332925ee99276f2fdaf42f1a1/raw/latest.json

Searching the GitHub username associated with that URL led to the account:

- https://github.com/PsVitaHomebrew

The account has a repository titled **dont-escape-vita**, described as an unofficial PS Vita port:

- https://github.com/PsVitaHomebrew/dont-escape-vita

## Why this matters

The Gist URL is a concrete lead connecting the APK's JSON metadata to the `PsVitaHomebrew` GitHub account. The `latest.json` filename suggests it may contain release or update metadata, but that purpose must be confirmed by inspecting the JSON contents and the APK code that references it.

The discovery does **not**, by itself, prove that the account authored, owns, or distributes the APK. It establishes that the APK (or an included configuration/resource) references a Gist under that account, and that the account contains a Vita port repository.

## Follow-up investigation

1. Preserve a copy of the exact JSON contents and record its retrieval date.
2. Inspect the APK's code/resources to identify the component that reads this URL and how each JSON field is used.
3. Inspect the Gist revision history and linked release/download URLs.
4. Compare package metadata, project names, build identifiers, and release artifacts against the `dont-escape-vita` repository.
5. Keep confirmed facts separate from hypotheses; do not attribute the APK to the account without corroborating evidence.

## Source links

- Raw JSON Gist: https://gist.githubusercontent.com/PsVitaHomebrew/78d0f7e332925ee99276f2fdaf42f1a1/raw/latest.json
- GitHub account: https://github.com/PsVitaHomebrew
- Vita port repository: https://github.com/PsVitaHomebrew/dont-escape-vita

## Scope note

This is a research/archive entry only. It does not modify Halo: Combat Evolved Vita source code, the BirchWood v1.1.3 baseline, or any runtime behavior.
