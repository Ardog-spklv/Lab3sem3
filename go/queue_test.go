package main

import (
	"testing"
	"github.com/stretchr/testify/assert"
)

func TestQueue(t *testing.T) {
	q := &MyQueue{}
	q.Push("A")
	q.Push("B")
	val, _ := q.Pop()
	assert.Equal(t, "A", val)
	val, _ = q.Pop()
	assert.Equal(t, "B", val)
	_, err := q.Pop()
	assert.Error(t, err)
}
