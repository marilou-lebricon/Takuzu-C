all : 
	cd src ; make

report:
	pdflatex -output-directory=doc doc/rapport.tex

clean :
	cd src ; make clean
	rm -f doc/*.aux doc/*.log doc/*.out doc/*.toc

help :
	@echo "Usage :"
	@echo " make [all]\t\tBuild the software"
	@echo " make report\t\tBuild the report PDF"
	@echo " make help\t\tDisplay this help"
	@echo " make clean\t\tDestroy Build Files"