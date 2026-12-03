package main

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestDoublyList(t *testing.T) {
	t.Run("PushPop", func(t *testing.T) {
		l := &DoublyList{}
		l.PushBack("A")
		l.PushFront("B")
		assert.Equal(t, []string{"B", "A"}, l.toSlice())
		l.PopBack()
		l.PopFront()
	})

	t.Run("EmptyOperations", func(t *testing.T) {
		l := &DoublyList{}
		l.PopFront()
		l.PopBack()
		l.RemoveByValue("X")
		l.RemoveAllByValue("X")
		l.RemoveBeforeValue("X")
		l.RemoveAfterValue("X")
		assert.Equal(t, "", l.GetBack())
		assert.False(t, l.Find("X"))
		assert.Error(t, l.RemoveAt(0))
		assert.Error(t, l.InsertBeforeAt(-1, "e"))
		assert.Error(t, l.InsertBeforeAt(1, "e"))
		assert.Error(t, l.InsertAfterAt(-1, "e"))
		assert.Error(t, l.InsertAfterAt(1, "e"))
	})

	t.Run("InsertMethods", func(t *testing.T) {
		l := &DoublyList{}
		l.PushBack("B")
		l.PushBack("D")
		l.PushBack("F")

		l.InsertBeforeAt(1, "C")
		l.InsertBeforeAt(0, "A")
		l.InsertBeforeAt(l.Size, "G")
		
		l.InsertAfterAt(0, "A2")
		l.InsertAfterAt(l.Size-1, "G2")
		
		l.InsertBeforeValue("B", "X")
		l.InsertBeforeValue("A", "Z")
		l.InsertAfterValue("C", "Y")
		l.InsertAfterValue("G2", "W")

		l.InsertBeforeValue("NONEXISTENT", "ERR")
		l.InsertAfterValue("NONEXISTENT", "ERR")
	})

	t.Run("RemoveMethods", func(t *testing.T) {
		l := &DoublyList{}
		for _, v := range []string{"A", "B", "C", "D", "E"} {
			l.PushBack(v)
		}

		l.RemoveByValue("C") // из середины
		l.RemoveByValue("A") // из головы
		l.RemoveByValue("E") // из хвоста
		l.RemoveByValue("NONEXISTENT")

		l2 := &DoublyList{}
		for _, v := range []string{"A", "X", "X", "B", "X"} {
			l2.PushBack(v)
		}
		l2.RemoveAllByValue("X")
		assert.Equal(t, []string{"A", "B"}, l2.toSlice())

		l3 := &DoublyList{}
		for _, v := range []string{"A", "B", "C"} {
			l3.PushBack(v)
		}
		l3.RemoveAt(1)
		assert.Equal(t, []string{"A", "C"}, l3.toSlice())
	})

	t.Run("RemoveBeforeAfter", func(t *testing.T) {
		l := &DoublyList{}
		l.PushBack("A")
		l.PushBack("B")
		l.PushBack("C")
		l.PushBack("D")
		
		l.RemoveBeforeValue("C")
		l.RemoveBeforeValue("C")
		
		l.PushBack("E")
		l.RemoveAfterValue("C")
		l.RemoveAfterValue("C")

		assert.Equal(t, []string{"C"}, l.toSlice())
	})

	t.Run("Serialization", func(t *testing.T) {
		l := &DoublyList{}
		l.PushBack("File")
		l.PushBack("Test")

		l.SaveText("dl.json")
		l2 := &DoublyList{}
		l2.LoadText("dl.json")
		assert.Equal(t, []string{"File", "Test"}, l2.toSlice())

		l.SaveBinary("dl.bin")
		l3 := &DoublyList{}
		l3.LoadBinary("dl.bin")
		assert.Equal(t, []string{"File", "Test"}, l3.toSlice())

		assert.Error(t, l2.LoadText("nonexistent.json"))
		assert.Error(t, l3.LoadBinary("nonexistent.bin"))

		os.Remove("dl.json")
		os.Remove("dl.bin")
	})
}
