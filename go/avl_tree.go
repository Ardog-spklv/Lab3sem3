package main

import (
	"encoding/gob"
	"encoding/json"
	"os"
)

type TreeNode struct { Key, Height int; Left, Right *TreeNode }
type AVLTree struct { Root *TreeNode }

func getHeight(n *TreeNode) int { if n == nil { return 0 }; return n.Height }
func maxInt(a, b int) int { if a > b { return a }; return b }
func updateHeight(n *TreeNode) { n.Height = 1 + maxInt(getHeight(n.Left), getHeight(n.Right)) }
func getBalance(n *TreeNode) int { if n == nil { return 0 }; return getHeight(n.Left) - getHeight(n.Right) }
func rotateRight(y *TreeNode) *TreeNode { x := y.Left; T2 := x.Right; x.Right = y; y.Left = T2; updateHeight(y); updateHeight(x); return x }
func rotateLeft(x *TreeNode) *TreeNode { y := x.Right; T2 := y.Left; y.Left = x; x.Right = T2; updateHeight(x); updateHeight(y); return y }
func balance(n *TreeNode) *TreeNode {
	if n == nil { return n }
	updateHeight(n)
	bf := getBalance(n)
	if bf > 1 && getBalance(n.Left) >= 0 { return rotateRight(n) }
	if bf < -1 && getBalance(n.Right) <= 0 { return rotateLeft(n) }
	if bf > 1 && getBalance(n.Left) < 0 { n.Left = rotateLeft(n.Left); return rotateRight(n) }
	if bf < -1 && getBalance(n.Right) > 0 { n.Right = rotateRight(n.Right); return rotateLeft(n) }
	return n
}
func insertNode(n *TreeNode, key int) *TreeNode {
	if n == nil { return &TreeNode{Key: key, Height: 1} }
	if key < n.Key { n.Left = insertNode(n.Left, key) } else if key > n.Key { n.Right = insertNode(n.Right, key) } else { return n }
	return balance(n)
}
func (t *AVLTree) Insert(key int) { t.Root = insertNode(t.Root, key) }
func (t *AVLTree) Contains(key int) bool {
	cur := t.Root
	for cur != nil {
		if key == cur.Key { return true }
		if key < cur.Key { cur = cur.Left } else { cur = cur.Right }
	}
	return false
}

func (t *AVLTree) inorder(n *TreeNode, res *[]int) {
	if n == nil { return }
	t.inorder(n.Left, res)
	*res = append(*res, n.Key)
	t.inorder(n.Right, res)
}
func (t *AVLTree) toSlice() []int {
	var res []int
	t.inorder(t.Root, &res)
	return res
}
func (t *AVLTree) fromSlice(data []int) {
	t.Root = nil
	for _, v := range data { t.Insert(v) }
}

// --- СЕРИАЛИЗАЦИЯ ---
func (t *AVLTree) SaveText(filename string) error {
	file, err := os.Create(filename); if err != nil { return err }; defer file.Close()
	return json.NewEncoder(file).Encode(t.toSlice())
}
func (t *AVLTree) LoadText(filename string) error {
	file, err := os.Open(filename); if err != nil { return err }; defer file.Close()
	var data []int
	if err := json.NewDecoder(file).Decode(&data); err != nil { return err }
	t.fromSlice(data)
	return nil
}
func (t *AVLTree) SaveBinary(filename string) error {
	file, err := os.Create(filename); if err != nil { return err }; defer file.Close()
	return gob.NewEncoder(file).Encode(t.toSlice())
}
func (t *AVLTree) LoadBinary(filename string) error {
	file, err := os.Open(filename); if err != nil { return err }; defer file.Close()
	var data []int
	if err := gob.NewDecoder(file).Decode(&data); err != nil { return err }
	t.fromSlice(data)
	return nil
}
