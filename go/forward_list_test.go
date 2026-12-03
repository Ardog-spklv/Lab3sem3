package main

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestForwardList(t *testing.T) {
	l := &ForwardList{}

	t.Run("Empty operations", func(t *testing.T) {
		l.PopFront()
		l.PopBack()
		l.RemoveByValue("X")
		l.RemoveAllByValue("X")
		l.RemoveBeforeValue("X")
		l.RemoveAfterValue("X")
		assert.False(t, l.Find("X"))
		assert.Error(t, l.RemoveAt(0))
		assert.Error(t, l.InsertBeforeAt(100, "err"))
	})

	t.Run("Push and Insert", func(t *testing.T) {
		l.PushBack("B")
		l.PushFront("A")
		l.PushBack("D")
		l.InsertAfterAt(1, "C")
		l.InsertBeforeAt(2, "X")
		
		l.InsertBeforeValue("D", "Y")
		l.InsertAfterValue("A", "Z")
		
		assert.Error(t, l.InsertBeforeAt(-1, "err"))
		assert.Error(t, l.InsertBeforeAt(100, "err"))
		assert.Error(t, l.InsertAfterAt(-1, "err"))
		assert.Error(t, l.InsertAfterAt(100, "err"))
	})

	t.Run("Insert into empty and values", func(t *testing.T) {
		empty := &ForwardList{}
		empty.InsertBeforeAt(0, "First")
		empty.InsertBeforeValue("First", "Zero")
		empty.InsertAfterValue("First", "Second")
		empty.InsertAfterValue("NONEXISTENT", "X")
		assert.Equal(t, 3, empty.Size)
		
		l.InsertAfterValue("NONEXISTENT", "X")
		l.InsertBeforeValue("NONEXISTENT", "X")
	})

	t.Run("Remove Methods", func(t *testing.T) {
		l.RemoveBeforeValue("D")
		l.RemoveAfterValue("A")
		l.RemoveAllByValue("B")
		l.RemoveByValue("C")
		l.RemoveAt(0)
		l.PopFront()
		l.PopBack()
		assert.Error(t, l.RemoveAt(100))
	})

	t.Run("Remove from head/tail", func(t *testing.T) {
		l2 := &ForwardList{}
		l2.PushBack("1")
		l2.RemoveBeforeValue("1")
		l2.RemoveAfterValue("1")
		l2.RemoveAllByValue("1")
		
		l3 := &ForwardList{}
		l3.PushBack("A")
		l3.PushBack("B")
		l3.RemoveBeforeValue("B")
		assert.Equal(t, 1, l3.Size)
		
		l4 := &ForwardList{}
		l4.PushBack("X")
		l4.RemoveByValue("X")
		l4.RemoveAllByValue("Y")
	})

	// --- НОВЫЙ БЛОК ДЛЯ 100% ПОКРЫТИЯ КРАСНЫХ ЗОН ---
	t.Run("Coverage Edge Cases", func(t *testing.T) {
		l := &ForwardList{}

		// Покрываем PopBack на пустом и RemoveAt(0) на пустом
		l.RemoveAt(0)
		l.PopBack()

		// Заполняем: A -> B -> C -> D
		l.PushBack("A")
		l.PushBack("B")
		l.PushBack("C")
		l.PushBack("D")

		// 1. Покрываем PopBack (когда элементов > 1)
		l.PopBack() // Удаляет D. Остается: A -> B -> C
		assert.Equal(t, 3, l.Size)

		// 2. Покрываем RemoveAt из середины (index > 0)
		l.RemoveAt(1) // Удаляет B. Остается: A -> C
		assert.Equal(t, 2, l.Size)

		// 3. Покрываем RemoveAllByValue (удаление из середины и хвоста)
		l.PushBack("X")
		l.PushBack("Y")
		l.PushBack("X")
		// Список: A -> C -> X -> Y -> X
		l.RemoveAllByValue("X") // Остается: A -> C -> Y
		assert.Equal(t, 3, l.Size)
		assert.False(t, l.Find("X"))

		// 4. Покрываем RemoveAfterValue (удаление из середины)
		l.RemoveAfterValue("A") // Удаляет C. Остается: A -> Y
		assert.Equal(t, 2, l.Size)

		// 5. Покрываем RemoveBeforeValue (удаление из середины)
		l.PushBack("Z")
		// Список: A -> Y -> Z
		l.RemoveBeforeValue("Z") // Удаляет Y. Остается: A -> Z
		assert.Equal(t, 2, l.Size)
		assert.False(t, l.Find("Y"))

		// 6. Покрываем InsertAfterValue в середину
		l.InsertAfterValue("A", "B") // Список: A -> B -> Z
		assert.Equal(t, 3, l.Size)
		assert.True(t, l.Find("B"))
	})

	t.Run("Serialization", func(t *testing.T) {
		s := &ForwardList{}
		s.PushBack("File")
		s.PushBack("Test")
		
		s.SaveText("fl.json")
		s2 := &ForwardList{}
		s2.LoadText("fl.json")
		assert.Equal(t, 2, s2.Size)

		s.SaveBinary("fl.bin")
		s3 := &ForwardList{}
		s3.LoadBinary("fl.bin")
		assert.Equal(t, 2, s3.Size)
		
		assert.Error(t, s2.LoadText("nonexistent.json"))
		assert.Error(t, s3.LoadBinary("nonexistent.bin"))
		
		os.Remove("fl.json")
		os.Remove("fl.bin")
	})
}
