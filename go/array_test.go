package main

import (
	"testing"
	"github.com/stretchr/testify/assert"
)

func TestArray(t *testing.T) {
	a := &MyArray{}
	t.Run("Push and Get", func(t *testing.T) {
		a.PushBack("A")
		a.PushBack("B")
		assert.Equal(t, 2, a.Length())
		val, _ := a.Get(1)
		assert.Equal(t, "B", val)
	})
	t.Run("Insert, Update, Remove", func(t *testing.T) {
		a.InsertAt(1, "C")
		a.UpdateAt(0, "X")
		a.RemoveByValue("X")
		a.RemoveAt(0)
		assert.Error(t, a.InsertAt(-1, "e"))
		assert.Error(t, a.UpdateAt(10, "e"))
		assert.Error(t, a.RemoveAt(10))
		_, err := a.Get(10)
		assert.Error(t, err)
	})
	t.Run("Serialization", func(t *testing.T) {
		a.SaveText("arr.json")
		a2 := &MyArray{}
		a2.LoadText("arr.json")
		assert.Equal(t, a.Length(), a2.Length())

		a.SaveBinary("arr.bin")
		a3 := &MyArray{}
		a3.LoadBinary("arr.bin")
		assert.Equal(t, a.Length(), a3.Length())
		
		// Ошибки загрузки
		assert.Error(t, a2.LoadText("nonexistent.json"))
		assert.Error(t, a3.LoadBinary("nonexistent.bin"))
	})
}
