include ../make.in

SRC=src/
BUILD=build/

MANSRC=codata.1.man \
	   codata.7.man \
	   codata_version.3.man \
	   codata_constant_type.3.man
MAN=$(patsubst %.man, $(BUILD)%, $(MANSRC))
MANPDF=$(patsubst %, %.pdf, $(MAN))
MANTXT=$(patsubst %, %.txt, $(MAN))
MANGZ=$(patsubst %, %.gz, $(MAN))
MANHTML=$(patsubst %, %.html, $(MAN))

all: dirs $(MAN) $(MANGZ) $(MANPDF) $(MANTXT) $(MANHTML) copygz

$(BOOKMAN): $(MANBUILD)
	bookman -p -a "$(FPM_AUTHOR)" -t $(FPM_NAME) -v "User Commands & Libary Calls" -r $(FPM_VERSION) $(MAN) > $(BOOKMAN)

.PHONY: dirs
dirs:
	mkdir -p build

$(BUILD)codata.7: $(SRC)codata.7.man
	cat $< $(SRC)examples.man $(SRC)seealso.man > tmp
	sed -E "s/@VERSION@/$(FPM_VERSION)/g;s/@DATE@/$(shell date +'%d %B %Y')/g" $< > tmp
	cat tmp \
		   ../data/build/codata_constants_2022.man \
		   ../data/build/codata_constants_2018.man \
		   ../data/build/codata_constants_2014.man \
           ../data/build/codata_constants_2010.man \
		   > $@
	rm -fv tmp

$(BUILD)codata.1: $(SRC)codata.1.man
	cat $< $(SRC)seealso.man > tmp
	sed -E "s/@VERSION@/$(FPM_VERSION)/g;s/@DATE@/$(shell date +'%d %B %Y')/g" tmp > $@
	rm -rfv tmp

$(BUILD)codata_version.3: $(SRC)codata_version.3.man
	cat $< $(SRC)seealso.man > tmp
	sed -E "s/@VERSION@/$(FPM_VERSION)/g;s/@DATE@/$(shell date +'%d %B %Y')/g" tmp > $@
	rm -rfv tmp

$(BUILD)codata_constant_type.3: $(SRC)codata_constant_type.3.man
	cat $< $(SRC)seealso.man > tmp
	sed -E "s/@VERSION@/$(FPM_VERSION)/g;s/@DATE@/$(shell date +'%d %B %Y')/g" tmp > $@
	rm -rfv tmp

%.pdf: %
	man -l -Tpdf $< > $@

$(BUILD)%.html: $(BUILD)%
	man -l -Thtml $< > $@

$(BUILD)%.gz: $(BUILD)%
	gzip -fk $^ > $@
	cp -fv $@ ./

$(BUILD)%.txt: $(BUILD)%
	man -l $< > $@

.PHONY: copygz
copygz:
	cp -fv $(BUILD)*.1.gz man1/
	cp -fv $(BUILD)*.3.gz man3/
	cp -fv $(BUILD)*.7.gz man7/

.PHONY: clean
clean:
	rm -rfv $(BUILD)* 
	rm -rfv man1/* 
	rm -rfv man3/* 
	rm -rfv man7/* 


