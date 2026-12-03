package main

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestAVLTree(t *testing.T) {
	t.Run("Empty and Contains", func(t *testing.T) {
		tree := &AVLTree{}
		// Покрываем return false для пустого дерева
		assert.False(t, tree.Contains(10)) 
	})

	t.Run("Insert and Contains", func(t *testing.T) {
		tree := &AVLTree{}
		tree.Insert(10)
		tree.Insert(20)
		tree.Insert(5)
		assert.True(t, tree.Contains(10))
		assert.True(t, tree.Contains(20))
		assert.False(t, tree.Contains(100))
	})

	t.Run("Rotations Coverage", func(t *testing.T) {
		// 1. LL (Left-Left) -> нужен rotateRight
		treeLL := &AVLTree{}
		treeLL.Insert(30)
		treeLL.Insert(20)
		treeLL.Insert(10)
		assert.True(t, treeLL.Contains(10))
		assert.Equal(t, 20, treeLL.Root.Key) // Корень должен сместиться

		// 2. RR (Right-Right) -> нужен rotateLeft
		treeRR := &AVLTree{}
		treeRR.Insert(10)
		treeRR.Insert(20)
		treeRR.Insert(30)
		assert.True(t, treeRR.Contains(30))
		assert.Equal(t, 20, treeRR.Root.Key) // Корень должен сместиться

		// 3. LR (Left-Right) -> rotateLeft(Left), затем rotateRight
		treeLR := &AVLTree{}
		treeLR.Insert(30)
		treeLR.Insert(10)
		treeLR.Insert(20)
		assert.True(t, treeLR.Contains(20))
		assert.Equal(t, 20, treeLR.Root.Key)

		// 4. RL (Right-Left) -> rotateRight(Right), затем rotateLeft
		treeRL := &AVLTree{}
		treeRL.Insert(10)
		treeRL.Insert(30)
		treeRL.Insert(20)
		assert.True(t, treeRL.Contains(20))
		assert.Equal(t, 20, treeRL.Root.Key)
	})

	t.Run("Duplicate Insert", func(t *testing.T) {
		// Покрываем ветку else в insertNode, когда ключ уже есть
		tree := &AVLTree{}
		tree.Insert(10)
		tree.Insert(10)
		assert.True(t, tree.Contains(10))
	})

	t.Run("Serialization", func(t *testing.T) {
		tree := &AVLTree{}
		tree.Insert(10)
		tree.Insert(20)
		tree.Insert(5)

		// Текстовая
		tree.SaveText("avl.json")
		t2 := &AVLTree{}
		t2.LoadText("avl.json")
		assert.Equal(t, len(tree.toSlice()), len(t2.toSlice()))
		assert.True(t, t2.Contains(20))

		// Бинарная
		tree.SaveBinary("avl.bin")
		t3 := &AVLTree{}
		t3.LoadBinary("avl.bin")
		assert.Equal(t, len(tree.toSlice()), len(t3.toSlice()))
		assert.True(t, t3.Contains(5))

		// Ошибки загрузки
		assert.Error(t, t2.LoadText("nonexistent.json"))
		assert.Error(t, t3.LoadBinary("nonexistent.bin"))

		// Очистка файлов
		os.Remove("avl.json")
		os.Remove("avl.bin")
	})
}
