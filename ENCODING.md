# Pawn source encoding

- `blinkrp.pwn` and `br_modules/*.inc` are stored in this repository as UTF-8 without a BOM.
- The root `.gitattributes` converts these files to Windows-1251 (CP1251) with CRLF line endings in the working tree, and converts them back to UTF-8 when committing.
- Keep the `.gitattributes` rules. Do not remove `working-tree-encoding=CP1251` or replace it with a generic UTF-8 rule.
- Use a recent Git client that supports `working-tree-encoding`. Older or alternative Git clients may leave the working files as UTF-8, which is not suitable for the legacy Pawn 3.10 compiler.
- If editing the files through GitHub's web editor, use normal Unicode text. Git will perform the CP1251 conversion on checkout.
- A GitHub-generated source ZIP may contain the repository's UTF-8 blobs rather than converted working-tree files. For the legacy compiler, use a Git checkout or a dedicated CP1251 export.
