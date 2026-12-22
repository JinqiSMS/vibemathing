.PHONY: all paper conjecture
TEX = xelatex -halt-on-error -interaction=nonstopmode -file-line-error
all: paper conjecture
paper:
	$(TEX) paper.tex
	bibtex paper
	$(TEX) paper.tex
	$(TEX) paper.tex
conjecture:
	$(TEX) conjecture.tex
