.PHONY: all build test coverage clean

all: build

build:
	@mkdir -p build
	@cd build && cmake .. -DCMAKE_BUILD_TYPE=Debug && make -j4

test: build
	@cd build && ./bin/tests

coverage: build
	@bash coverage.sh

run: build
	@cd build && ./bin/main_app

clean:
	@rm -rf build coverage_report coverage.info coverage.filtered.info
	@find . -name "*.gcda" -delete 2>/dev/null
	@find . -name "*.gcno" -delete 2>/dev/null

help:
	@echo "Доступные команды:"
	@echo "  make build    - собрать проект"
	@echo "  make test     - запустить тесты"
	@echo "  make coverage - сгенерировать отчет о покрытии"
	@echo "  make run      - запустить основное приложение"
	@echo "  make clean    - очистить проект"
	@echo "  make help     - показать эту справку"
