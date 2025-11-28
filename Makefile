all : 
	cd src ; make

report:
	pdflatex -output-directory=doc doc/rapport.tex

clean :
	cd src ; make clean
	rm -f doc/*.aux doc/*.log doc/*.out doc/*.toc

help:
	@printf "Usage:\n"
	@printf " make [all]\t\tBuild the software\n"
	@printf " make report\t\tBuild the report PDF\n"
	@printf " make help\t\tDisplay this help\n"
	@printf " make clean\t\tDestroy Build Files\n"