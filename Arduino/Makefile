SKETCH ?= main.cpp
.PHONY: run install build clean fclean test demo

run: build
	@node visualize/server.mjs

demo: SKETCH = examples/grove.cpp
demo: run

install:
	@sh visualize/install.sh

build: install
	@sh visualize/build.sh "$(SKETCH)" sketch

clean:
	$(RM) -r .build

fclean: clean
	$(RM) -r .tools

test: install
	@sh visualize/build.sh tests/compat.cpp test
	@node tests/compat.mjs
	@sh visualize/build.sh tests/grove.cpp grove
	@node tests/grove.mjs
