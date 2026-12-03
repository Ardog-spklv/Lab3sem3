package main

import "testing"

func BenchmarkArrayPush(b *testing.B) {
	for i := 0; i < b.N; i++ {
		a := &MyArray{}
		for j := 0; j < 100; j++ { a.PushBack("item") }
	}
}

func BenchmarkAVLInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		tree := &AVLTree{}
		for j := 0; j < 100; j++ { tree.Insert(j) }
	}
}

func BenchmarkHashTableInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		h := NewHashTable(100, 0)
		for j := 0; j < 100; j++ { h.Insert("key", "value") }
	}
}
