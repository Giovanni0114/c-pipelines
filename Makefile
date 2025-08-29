.PHONY: all clean

all: letter numberer splitter runner dynamic-runner

letter: letter.c
	cc letter.c -o letter

numberer: numberer.c
	cc numberer.c -o numberer

splitter: splitter.c
	cc splitter.c -o splitter

runner: runner.c
	cc runner.c -o runner

dynamic-runner: dynamic-runner.c
	cc dynamic-runner.c -o dynamic-runner

clean:
	rm -f letter numberer splitter
