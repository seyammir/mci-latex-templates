# MCI LaTeX templates

Reusable report, thesis and calculation-notes starters. Each folder builds independently.

These starters build on the [`mcidoc` class](https://github.com/dTmC0945/C-MCI-LaTeX-Class-mcidoc) by **D. T. McGuiness**. Thank you for creating the `mcidoc` class. The original class is included unchanged; the accompanying support packages and starter files are separate additions.

| Template | Main document | Preview | Instructions |
| --- | --- | --- | --- |
| Laboratory or project report | [report/main.tex](report/main.tex) | [PDF](report/main.pdf) | [Report README](report/README.md) |
| Bachelor's or master's thesis | [thesis/main.tex](thesis/main.tex) | [PDF](thesis/main.pdf) | [Thesis README](thesis/README.md) |
| Calculation assignments / worked exercises | [notes/main.tex](notes/main.tex) | [PDF](notes/main.pdf) | [Notes README](notes/README.md) |

## Quick start

1. Copy the complete `report`, `thesis` or `notes` folder, including its hidden `.latexmkrc` file and `.vscode` folder.
2. Edit `metadata.tex`: title, full author name(s), student ID(s), course or study program, supervisor and date. Select `BSc` or `MSc` for a thesis.
3. Replace the draft chapters in `sections/`, summaries in `frontmatter.tex` and source placeholder in `references.bib`. The numerical examples are synthetic.
4. Compile from the copied folder:

   ```sh
   latexmk main.tex
   ```

5. Open `main.pdf` and review the result. Replace all `OFFEN` / `OPEN` placeholders before submission.

For short calculation assignments, choose `notes`: edit `metadata.tex` and `exercises.tex`. It has a compact first-page heading, numbered problems, solution steps and result boxes. Contents are off by default, and Biber is unnecessary unless bibliography support is added. Its independent [README](notes/README.md) covers the commands and switches below.

## Requirements and compilation

Use a recent TeX Live, MacTeX or MiKTeX installation with **LuaLaTeX**, **latexmk** and **Biber**. A full TeX Live installation includes the packages and fonts used here. Keep the bundled `mcidoc.cls` beside `main.tex`.

The compact Notes starter only needs LuaLaTeX and latexmk; its default build does not use Biber.

The `.latexmkrc` file selects LuaLaTeX. `latexmk` runs Biber and repeats LaTeX as needed to resolve citations and references. Without `latexmk`, run:

```sh
lualatex main.tex
biber main
lualatex main.tex
lualatex main.tex
```

On Overleaf, upload a complete template folder, select `main.tex` as the main document and **LuaLaTeX** as the compiler. Use a sufficiently recent TeX Live version if the class's key-processing commands are unavailable.

On Windows, templates can also be built from the distribution root:

```powershell
.\build.ps1
.\build.ps1 -Template report
.\build.ps1 -Template thesis
.\build.ps1 -Template notes
```

### VS Code and LaTeX Workshop

Open the distribution root or a copied template folder with **File > Open Folder**. Keep the `.vscode` folder when copying a starter: each template includes its own workspace settings.

1. Open the desired template's `main.tex`.
2. Press **Ctrl+Alt+B**, or run **LaTeX Workshop: Build with recipe** from the Command Palette and choose **latexmk (LuaLaTeX)**.
3. Open `main.pdf`, or run **LaTeX Workshop: View LaTeX PDF file**.

The bundled `.vscode/settings.json` selects LuaLaTeX explicitly, runs the build from the document's folder and keeps the PDF beside `main.tex`. Latexmk reads that folder's `.latexmkrc`, runs Biber where needed and resolves references. Both manual and automatic builds use the same recipe. Some other recipes pass `-pdf`, which selects pdfLaTeX and overrides the engine configured in `.latexmkrc`.

Automatic builds run when a dependency changes on disk. Set `latex-workshop.latex.autoBuild.run` to `onSave` to build on saving a `.tex` file, or `never` for manual builds only. If VS Code was already open when these settings were added, run **Developer: Reload Window** once.

If a build still fails, open **View > Output** and select **LaTeX Workshop** for the selected command, or **LaTeX Compiler** for the TeX error. A `latexmk`/`lualatex` command-not-found error means the TeX installation must be available on VS Code's PATH; restart VS Code after installing or changing it.

## Files to edit

| File or folder | Purpose |
| --- | --- |
| `metadata.tex` | Document identity and `\SetMCI` options |
| `frontmatter.tex` | Report summary or thesis abstracts and optional acknowledgments |
| `main.tex` | Chapter order, bibliography and back matter |
| `sections/` | Chapter text, symbol overview and appendix |
| `references.bib` | Bibliographic records |
| `figures/` | Figures, preferably vector PDFs for diagrams |
| `data/` | Measurement data and associated documentation |
| `code/` | Example Python/C++ source files used by the report/thesis appendix |
| `preamble.tex` | Additional packages and document-specific settings |
| `mci-template.sty` | Template typography, helper commands and class compatibility fixes |
| `mcidoc.cls` | Original class; customize through the other files |

The support-package copies are independent. Report and thesis retain the creator's font families (Gudea body text and the native heading/monospaced fonts), 1.5 line spacing and caption typography throughout. The thesis also retains the creator's opening-page layout. Notes keeps its compact TeX Gyre Heros layout at 11 pt with 1.15 spacing. Add document-specific typography overrides in `preamble.tex`, or adjust the relevant support package.

## What comes from mcidoc, and what these templates add

The bundled `mcidoc.cls` is unchanged. The class supplies the document modes, KOMA-Script document foundation, `\SetMCI` metadata, BSc/MSc degree wording, native covers, thesis declarations, abstract and acknowledgment support, embargo and company/double-degree options. German/English branches and packages such as Babel and `siunitx` also originate in the class. These starters configure those features and adapt their output through separate support packages.

### Report and thesis support

| Area | Template changes or additions |
| --- | --- |
| Typography | Retain the class's Gudea body font, native heading/monospaced fonts, 1.5 line spacing and small captions with bold labels. Keep template body margins of 28 mm left and 25 mm right/top/bottom, plus protection against isolated lines. Unicode punctuation mapping supports the native T1 fonts. |
| Thesis opening pages | Retain the creator's cover and native declaration/abstract appearance. Add centered Roman page numbers. Abstract selection remains German + English for `DE`, and English only for `EN`. |
| Report cover | Follow the creator's blue title, cover spacing and bottom metadata-block arrangement. Retain the template's German/English field names, course/cohort order, report type, optional group and submission date. Add the optional `MCISummary` environment. |
| Numbering and order | Use an unnumbered cover, Roman front matter and main text starting at Arabic 1. Move figure/table lists from the native position after the contents to after the bibliography. Continue the Roman sequence through lists, symbols and appendix with `\MCIPrintBackMatter`. |
| Headers and footers | Configure chapter/section running headings, author name and page number; truncate long headings and names to fit. |
| Language | Apply the configured document language and decimal formatting consistently. Add `\MCIText{Deutsch}{English}`; source prose and sample headings still need translation. |
| Bibliography | Load `biblatex` with Biber and IEEE numeric references in citation order. Print the bibliography explicitly in `main.tex` and disable the thesis class's automatic bibliography to avoid duplicate output. |
| Citations and quotations | Add `\mcicite` with superscript citations by default, `\mciquote` for short quotations and `mcilongquote` for longer quotations. |
| References and captions | Add `\figref`, `\tabref` and `\eqnref`, abbreviated reference labels and figure/table lists in the contents. Retain the class's placement of table captions above tables and figure captions below figures. |
| Code examples | Use the class's existing `listings` package and `mainStyle`. Add Python/C++ source files and appendix examples with captions and cross-references; document external-file, embedded and inline code. |
| Writing options | Add `\offen{...}` for draft placeholders and `mcimethods` for methods text. `\MCIBiosciencetrue` selects baseline citation brackets and ragged-right methods; course-specific citation styles and prose conventions still require the appropriate content/settings. |

These formatting choices are starter defaults, not additional requirements imposed by `mcidoc`. The report and thesis copies of `mci-template.sty` differ and belong with their respective folders.

### Calculation notes support

The class's native Notes mode has a separate cover and lecture-note layout. `notes/notes-template.sty` adapts it for assignments by adding:

- A compact first-page heading with course, sheet number, author, student ID and due date, followed immediately by the problems.
- Numbered `exercise` environments, optional problem titles, `\given`, `\find`, `\solution` and boxed `\result{...}` commands.
- Equation numbering per exercise, such as `(1.1)` and `(2.1)`.
- TeX Gyre Heros at 11 pt, 1.15 line spacing, compact equation spacing and running headings/footers.
- German/English selection and `\NotesText{Deutsch}{English}`.
- Optional contents, disabled by default, and a default build without bibliography processing.

### Compatibility fixes

The support packages also handle these upstream class problems:

- An unscoped report `\clearpage` redefinition that can omit body content from the PDF.
- A stale author value in the thesis declaration.
- Undefined legacy metadata commands on the German report cover.
- The missing `tabularx` dependency and literal `a` in the English report supervisor field.
- Report contents/list switches incorrectly reading thesis settings.
- English report language selection not being applied to Babel.

Keep the corresponding support package loaded to retain these fixes; they do not modify `mcidoc.cls`.

### Project and build files

The distribution adds independently usable folders, separated metadata/front matter/chapters, symbol and appendix starters, synthetic worked examples, figure/data folders, per-template READMEs and [the class guide](mcidoc-guide.md). Each `.latexmkrc` selects LuaLaTeX, resolves references and cleans generated files; report/thesis builds also run Biber. `.vscode/settings.json` selects the LuaLaTeX recipe for LaTeX Workshop in the distribution and each standalone starter. `build.ps1` builds one or all starters on Windows, and `.gitignore` excludes temporary build artifacts. Upstream attribution and license notices are retained.

## English language

In `metadata.tex`, change:

```latex
Language = EN,%
```

This changes generated labels and selects decimal points for `siunitx`. It **does not translate document content**. Translate metadata text, chapter headings and prose, captions, plot axes/legends, table headings, symbol descriptions and appendix text. An English thesis prints the English abstract only; a German thesis prints both abstracts. Keep the abstract environments in the preamble.

The IEEE citation style is unchanged. Check that English is permitted for the particular submission. Optional bilingual text can use `\MCIText{Deutsch}{English}`.

## References, figures and equations

The template loads `biblatex` with Biber and IEEE numeric citations, ordered by first citation. Register additional databases in `preamble.tex`. Replace the supplied source placeholder with verified records.

```latex
Eine belegte Aussage.\mcicite{source-key}
Eine Aussage mit genauer Fundstelle.\mcicite[S.~12]{source-key}
```

Use `\figref{label}`, `\tabref{label}` and `\eqnref{label}` for consistent references. Place a `\label` after its figure/table caption. Give captions a short optional list title:

```latex
\caption[Short list title]{Full explanatory caption.}
\label{fig:example}
```

Table captions go above the table; figure captions go below the figure. Use `\qty{12.3}{\volt}` and `\unit{\volt}` for quantities and units. The worked examples demonstrate these commands, an uncertainty calculation and a grayscale plot.

## Source-code listings

`mcidoc` already loads `listings` and selects its `mainStyle`, which supplies syntax highlighting, line numbers, a frame and captions above the code. The appendix demonstrates Python and C++ using the example source files in `code/`. Both programs print `80.0 ohm`; their inputs are illustrative, not measurements. LaTeX displays the files without executing them, so a Python interpreter or C++ compiler is not needed to build the document.

Include an external file with a language, caption and label:

```latex
\lstinputlisting[
  language=Python,
  caption={Resistance calculation},
  label={lst:resistance}
]{code/resistance.py}
```

Use `language=C++` for C++, or select another language supported by `listings`. The appendix uses `float=htbp` to keep each short example together; omit that option for long listings that should break across pages. Reference the result with `Listing~\ref{lst:resistance}`. The supplied appendix uses `\MCIText{Deutsch}{English}` for bilingual captions.

For short code embedded directly in a `.tex` file:

```latex
\begin{lstlisting}[language=Python,caption={Resistance calculation},label={lst:inline}]
voltage_v = 12.0
current_a = 0.150
print(voltage_v / current_a)
\end{lstlisting}
```

Use `\lstinline[language=Python]|voltage_v / current_a|` for inline code. An optional `\lstlistoflistings` can be placed with the other back-matter lists. Replace the demonstration files with the code relevant to the submission and cite any external code.

## Structure and options

The cover is unnumbered. Front matter uses Roman numerals; the main text starts at 1. The bibliography is followed by figure/table lists, symbols and the appendix, continuing the earlier Roman sequence. `\MCIPrintBackMatter` performs that transition. Disable unused lists with the `Figures` and `Tables` switches in `metadata.tex`; remove unused symbol/appendix inputs from `main.tex`.

For bioscience formatting, set `\MCIBiosciencetrue` in `metadata.tex`. Citations then use baseline brackets and must be placed before punctuation; `mcimethods` uses ragged-right text. Apply the required tense and any course-specific citation style to the content as well.

For company supervision, embargo, double degrees and other class features, see [the mcidoc guide](mcidoc-guide.md). It describes the class itself; the support packages override some native behavior.

## Cleaning and sharing

Run `latexmk -c main.tex` in a template folder to remove build files while retaining the PDF. The configuration also removes the class-generated abstract and acknowledgment files. Their editable source remains in `frontmatter.tex`.

Share the complete distribution or either complete template folder. Retain `mcidoc.cls`, `mci-template.sty`, `.latexmkrc` and the attribution/license notices. Generated logs, auxiliary files and synchronization files are unnecessary.

Before submission, resolve placeholders, replace synthetic data, complete sources, update the symbol overview, check cross-references and inspect the PDF in grayscale. Assignment instructions and approved program-specific requirements take precedence over starter defaults.
