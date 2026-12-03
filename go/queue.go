package main

import "errors"

type MyQueue struct { MyArray }

func (q *MyQueue) Push(val string) { q.PushBack(val) }
func (q *MyQueue) Pop() (string, error) {
	if q.Length() == 0 { return "", errors.New("empty queue") }
	val, _ := q.Get(0)
	q.RemoveAt(0)
	return val, nil
}
