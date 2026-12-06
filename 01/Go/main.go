package main

import (
	"bufio"
	"fmt"
	"log"
	"os"
	"strconv"
)

const n = 3

type entity struct {
	ID    int
	Count int
}

func moreFrequent(a, b entity) bool {
	return a.Count > b.Count
}

func lessFrequent(a, b entity) bool {
	return a.Count < b.Count
}

func keepBest(best []entity, e entity, cmp func(a, b entity) bool) []entity {
	i := 0
	for i < len(best) && !cmp(e, best[i]) {
		i++
	}

	if i >= n {
		return best
	}

	best = append(best, entity{})
	copy(best[i+1:], best[i:])
	best[i] = e

	if len(best) > n {
		best = best[:n]
	}

	return best
}

func product(entities []entity) int {
	result := 1
	for _, e := range entities {
		result *= e.ID
	}

	return result
}

func solve(counts map[int]int) (maxProd, minProd int) {
	if len(counts) < n {
		return 0, 0
	}

	topN := make([]entity, 0, n+1)
	botN := make([]entity, 0, n+1)

	for id, c := range counts {
		e := entity{ID: id, Count: c}
		topN = keepBest(topN, e, moreFrequent)
		botN = keepBest(botN, e, lessFrequent)
	}

	return product(topN), product(botN)
}

func main() {
	scanner := bufio.NewScanner(os.Stdin)
	counts := make(map[int]int, 0)

	for scanner.Scan() {
		ID, err := strconv.Atoi(scanner.Text())
		if err != nil {
			log.Fatal(err)
		}

		counts[ID]++
	}

	if err := scanner.Err(); err != nil {
		log.Fatal(err)
	}

	top, bot := solve(counts)
	fmt.Println(top, bot)
}
