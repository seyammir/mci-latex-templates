# Thesis template

A German bachelor's/master's thesis starter using `mcidoc` and `mci-template.sty`.

## Start

Copy this entire folder, including `.latexmkrc` and `.vscode`. Edit these files:

| File | What to change |
| --- | --- |
| `metadata.tex` | Title, full author name, student ID, degree, study program, supervisor, signing place and date |
| `frontmatter.tex` | German/English abstracts and optional acknowledgments |
| `sections/` | Chapter content, symbol overview and appendix |
| `references.bib` | Replace the placeholder with verified sources |
| `code/` | Replace the example Python/C++ files with relevant source code |
| `main.tex` | Add, remove or reorder chapter inputs |
| `preamble.tex` | Additional packages, bibliography files and settings |

Select `Degree = BSc` or `MSc`. Enter the entire author name in `StudentName/Name`; `Prefix` and `Postfix` are for academic titles. Use the actual signing date rather than the build date.

Put graphics in `figures/` and data in `data/`. The numerical examples are **synthetic**. Replace all `OFFEN` / `OPEN` placeholders and demonstration content before submission.

## Build

Install a recent TeX Live, MacTeX or MiKTeX distribution with LuaLaTeX, latexmk and Biber. From this folder, run:

```sh
latexmk main.tex
```

Open `main.pdf`. The configuration selects LuaLaTeX and runs Biber automatically. Alternatively, run `lualatex main.tex`, `biber main`, then `lualatex main.tex` twice. On Overleaf, upload the whole folder, select `main.tex` and choose LuaLaTeX.

In VS Code with LaTeX Workshop, open this folder (or the distribution root), open `main.tex` and press **Ctrl+Alt+B**. The included `.vscode/settings.json` selects **latexmk (LuaLaTeX)** for manual and automatic builds. If settings were added while the editor was open, run **Developer: Reload Window** once. Change `latex-workshop.latex.autoBuild.run` to `onSave` or `never` to adjust automatic building.

After a successful build, `latexmk -c main.tex` removes auxiliary files and preserves the PDF.

## Abstracts and optional pages

Keep `frontmatter.tex` in the preamble, before `\begin{document}`. The class writes abstract/acknowledgment text to temporary files; always edit the environments in `frontmatter.tex`, not those generated files. Keep each closing environment command on its own line.

- `Language = DE` prints the German Zusammenfassung and English Abstract.
- `Language = EN` prints the English Abstract only.
- Uncomment the complete `Acknowledgments` environment to include a personal acknowledgment.
- `Novelty = set` includes the class declaration; use the wording required by the program.
- `Embargo = unset` omits the embargo page. For an approved embargo, supply its end date as `{DD.MM.YYYY}`.

Keep the `%` line endings in multiline `\SetMCI` blocks. Values containing commas belong in braces.

## Switch to English

Set `Language = EN` in `metadata.tex`. Generated labels switch to English and `siunitx` uses decimal points. Then translate:

1. The title, program information and any acknowledgment.
2. Chapter headings and prose.
3. Table headings, captions, plot axes and legends.
4. Symbol descriptions and appendix text.

Complete the English abstract; the German abstract may remain in the source without being printed. Language selection does not translate source content. The IEEE citation style remains the same. Use English where permitted by the program. For optional bilingual text, use `\MCIText{Deutsch}{English}`.

## Writing commands

```latex
\qty{12.3}{\volt}             % Number and unit
\unit{\volt}                 % Unit only
\figref{fig:setup}
\tabref{tab:results}
\eqnref{eq:model}
A supported statement.\mcicite{source-key}
\mcicite[p.~12]{source-key}   % Citation with a locator
```

Add sources to `references.bib`; the bibliography is printed in citation order. Put labels after figure/table captions and use a concise optional list title:

```latex
\caption[Short title]{Full explanatory caption.}
\label{fig:example}
```

Figure captions belong below graphics; table captions belong above data. Reference every figure/table in the text. The sample chapters demonstrate equations, units, uncertainty calculations and plots.

For bioscience formatting, enable `\MCIBiosciencetrue`: move citations before punctuation, write methods/results in the past tense and use `mcimethods` for ragged-right methods. Apply any prescribed course citation style separately.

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

## Structure and appearance

The creator's typography is retained throughout: Gudea body text, native heading/monospaced fonts, 1.5 line spacing and small captions with bold labels. The opening pages retain the native declaration/abstract layout with centered Roman page numbers. The support package keeps the template's body margins, compatibility fixes and writing helpers. Add document-specific overrides in `preamble.tex`.

The main text starts at Arabic 1. The bibliography is printed explicitly in `main.tex`; leave `Thesis/Bibliography/Print = unset` to avoid duplicate output. `\MCIPrintBackMatter` prints enabled figure/table lists and resumes Roman numbering for lists, symbols and appendix. Disable unused lists in `Thesis/ToC`, and remove unused symbol/appendix inputs from `main.tex`.

Keep both `mcidoc.cls` and this folder's `mci-template.sty`. The folder builds independently of the report template. Retain its attribution/license notices when sharing. Company-supervised and double-degree options require additional metadata and a layout check; consult the full distribution's class guide or the [mcidoc documentation](https://dtmc0945.github.io/C-MCI-LaTeX-Class-mcidoc/).
