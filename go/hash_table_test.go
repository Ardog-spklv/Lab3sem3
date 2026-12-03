package main

import (
	"os"
	"testing"
	"github.com/stretchr/testify/assert"
)

func TestHashTable(t *testing.T) {
	t.Run("Linear Probing", func(t *testing.T) {
		h := NewHashTable(10, 0)
		h.Insert("a", "1")
		h.Insert("k", "2") // Коллизия
		h.Insert("b", "3")
		h.Insert("a", "new") // Обновление существующего
		
		assert.Equal(t, "new", h.Get("a"))
		assert.Equal(t, "2", h.Get("k"))
		assert.Equal(t, "3", h.Get("b"))
		assert.GreaterOrEqual(t, h.Collisions, 1)
		
		h.Remove("a")
		assert.Equal(t, "", h.Get("a"))
		h.Remove("a") // Повторное удаление
		assert.Equal(t, "", h.Get("nonexistent"))
	})
	
	t.Run("Double Hashing", func(t *testing.T) {
		h := NewHashTable(10, 1)
		h.Insert("b", "3")
		h.Insert("l", "4")
		h.Insert("v", "5")
		h.Insert("b", "new") // Обновление
		
		assert.Equal(t, "new", h.Get("b"))
		assert.Equal(t, "4", h.Get("l"))
		assert.Equal(t, "5", h.Get("v"))
		
		h.Remove("b")
		assert.Equal(t, "", h.Get("b"))
		h.Remove("b") // Повторное
		assert.Equal(t, "", h.Get("nonexistent"))
	})
	
	t.Run("Resize", func(t *testing.T) {
		h := NewHashTable(2, 0)
		h.Insert("1", "v1")
		h.Insert("2", "v2")
		h.Insert("3", "v3") // Вызовет resize
		h.Insert("4", "v4")
		assert.Equal(t, "v3", h.Get("3"))
		assert.Equal(t, "v4", h.Get("4"))
	})
	
	t.Run("NewHashTable with invalid capacity", func(t *testing.T) {
		h := NewHashTable(0, 0)
		assert.Equal(t, 100, h.Capacity)
	})

	t.Run("Serialization", func(t *testing.T) {
		h := NewHashTable(10, 0)
		h.Insert("apple", "1")
		h.Insert("banana", "2")

		// Тест текстовой сериализации
		h.SaveText("ht.json")
		h2 := NewHashTable(10, 0)
		h2.LoadText("ht.json")
		assert.Equal(t, "1", h2.Get("apple"))
		assert.Equal(t, "2", h2.Get("banana"))

		// Тест бинарной сериализации
		h.SaveBinary("ht.bin")
		h3 := NewHashTable(10, 0)
		h3.LoadBinary("ht.bin")
		assert.Equal(t, "1", h3.Get("apple"))
		assert.Equal(t, "2", h3.Get("banana"))

		// Проверка обработки ошибок при чтении несуществующих файлов
		assert.Error(t, h2.LoadText("nonexistent.json"))
		assert.Error(t, h3.LoadBinary("nonexistent.bin"))

		// Очистка временных файлов
		os.Remove("ht.json")
		os.Remove("ht.bin")
	})
}
