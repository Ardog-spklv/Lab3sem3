package main

import (
	"testing"
	"github.com/stretchr/testify/assert"
)

func TestStack(t *testing.T) {
	s := &MyStack{}
	s.Push("1")
	s.Push("2")
	val, _ := s.Pop()
	assert.Equal(t, "2", val)
	val, _ = s.Pop()
	assert.Equal(t, "1", val)
	_, err := s.Pop()
	assert.Error(t, err)
}
