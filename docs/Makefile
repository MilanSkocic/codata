all: 
	make -C ../man
	mkdir -p man/
	cp -fv ../man/build/*.pdf man/
	cp -fv ../man/build/*.html man/


.PHONY: clean
clean: 
	rm -rfv man/*
