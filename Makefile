srcdir = src
bindir = bin
docdir = doc
savedir = save

SRC = $(wildcard $(srcdir)/*.c)
OBJ = $(subst $(srcdir), $(bindir),$(SRC:.c=.o))

all: $(bindir)/main 

$(bindir)/main: $(OBJ)
	@gcc -Wall $^ -o $@

$(bindir)/%.o : $(srcdir)/%.c 
	gcc -c $< -o $@

.PHONY : clean

clean :
	rm -f $(bindir)/$(OBJ)

.PHONY : save
	
save : 
	cp $(srcdir)/* $(savedir)/

.PHONY : restore


restore:
	cp $(savedir)/* $(srcdir)/

# crée l'arborescence et met les fichiers au bon endroit
init: 
	mkdir -p $(srcdir) $(bindir) $(docdir) $(savedir)
	mv *.c $(srcdir)/ 
	mv *.h $(srcdir)/

.PHONY : doc
doc:
	doxygen Doxyfile
