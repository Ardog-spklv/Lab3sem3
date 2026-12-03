package main

import "errors"

type MyStack struct { MyArray }

func (s *MyStack) Push(val string) { s.PushBack(val) }
func (s *MyStack) Pop() (string, error) {
	if s.Length() == 0 { return "", errors.New("empty stack") }
	val, _ := s.Get(s.Length() - 1)
	s.RemoveAt(s.Length() - 1)
	return val, nil
}
