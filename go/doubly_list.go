package main

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type DNode struct {
	Data string
	Prev *DNode
	Next *DNode
}
type DoublyList struct {
	Head *DNode
	Tail *DNode
	Size int
}

func (l *DoublyList) PushFront(val string) {
	n := &DNode{Data: val}
	if l.Head == nil { l.Head, l.Tail = n, n } else { n.Next = l.Head; l.Head.Prev = n; l.Head = n }
	l.Size++
}
func (l *DoublyList) PushBack(val string) {
	n := &DNode{Data: val}
	if l.Tail == nil { l.Head, l.Tail = n, n } else { n.Prev = l.Tail; l.Tail.Next = n; l.Tail = n }
	l.Size++
}
func (l *DoublyList) InsertBeforeAt(index int, val string) error {
	if index < 0 || index > l.Size { return errors.New("out of range") }
	if index == 0 { l.PushFront(val); return nil }
	if index == l.Size { l.PushBack(val); return nil }
	cur := l.Head
	for i := 0; i < index; i++ { cur = cur.Next }
	n := &DNode{Data: val, Prev: cur.Prev, Next: cur}
	cur.Prev.Next = n
	cur.Prev = n
	l.Size++
	return nil
}
func (l *DoublyList) InsertAfterAt(index int, val string) error {
	if index < 0 || index >= l.Size { return errors.New("out of range") }
	if index == l.Size-1 { l.PushBack(val); return nil }
	cur := l.Head
	for i := 0; i < index; i++ { cur = cur.Next }
	n := &DNode{Data: val, Next: cur.Next, Prev: cur}
	cur.Next.Prev = n
	cur.Next = n
	l.Size++
	return nil
}
func (l *DoublyList) InsertBeforeValue(target, val string) {
	cur := l.Head
	for cur != nil && cur.Data != target { cur = cur.Next }
	if cur == nil { return }
	if cur == l.Head { l.PushFront(val); return }
	n := &DNode{Data: val, Prev: cur.Prev, Next: cur}
	cur.Prev.Next = n
	cur.Prev = n
	l.Size++
}
func (l *DoublyList) InsertAfterValue(target, val string) {
	cur := l.Head
	for cur != nil && cur.Data != target { cur = cur.Next }
	if cur == nil { return }
	if cur == l.Tail { l.PushBack(val); return }
	n := &DNode{Data: val, Next: cur.Next, Prev: cur}
	cur.Next.Prev = n
	cur.Next = n
	l.Size++
}
func (l *DoublyList) PopFront() {
	if l.Head == nil { return }
	l.Head = l.Head.Next
	if l.Head != nil { l.Head.Prev = nil } else { l.Tail = nil }
	l.Size--
}
func (l *DoublyList) PopBack() {
	if l.Tail == nil { return }
	l.Tail = l.Tail.Prev
	if l.Tail != nil { l.Tail.Next = nil } else { l.Head = nil }
	l.Size--
}
func (l *DoublyList) RemoveAt(index int) error {
	if index < 0 || index >= l.Size { return errors.New("out of range") }
	if index == 0 { l.PopFront(); return nil }
	if index == l.Size-1 { l.PopBack(); return nil }
	cur := l.Head
	for i := 0; i < index; i++ { cur = cur.Next }
	cur.Prev.Next = cur.Next
	cur.Next.Prev = cur.Prev
	l.Size--
	return nil
}
func (l *DoublyList) RemoveByValue(val string) {
	cur := l.Head
	for cur != nil && cur.Data != val { cur = cur.Next }
	if cur == nil { return }
	if cur == l.Head { l.PopFront(); return }
	if cur == l.Tail { l.PopBack(); return }
	cur.Prev.Next = cur.Next
	cur.Next.Prev = cur.Prev
	l.Size--
}
func (l *DoublyList) RemoveAllByValue(val string) {
	cur := l.Head
	for cur != nil {
		next := cur.Next
		if cur.Data == val {
			if cur == l.Head { l.PopFront() } else if cur == l.Tail { l.PopBack() } else {
				cur.Prev.Next = cur.Next
				cur.Next.Prev = cur.Prev
				l.Size--
			}
		}
		cur = next
	}
}
func (l *DoublyList) RemoveBeforeValue(target string) {
	cur := l.Head
	for cur != nil && cur.Data != target { cur = cur.Next }
	if cur == nil || cur.Prev == nil { return }
	t := cur.Prev
	if t.Prev != nil { t.Prev.Next = cur } else { l.Head = cur }
	cur.Prev = t.Prev
	l.Size--
}
func (l *DoublyList) RemoveAfterValue(target string) {
	cur := l.Head
	for cur != nil && cur.Data != target { cur = cur.Next }
	if cur == nil || cur.Next == nil { return }
	t := cur.Next
	if t.Next != nil { t.Next.Prev = cur } else { l.Tail = cur }
	cur.Next = t.Next
	l.Size--
}
func (l *DoublyList) Find(val string) bool {
	cur := l.Head
	for cur != nil { if cur.Data == val { return true }; cur = cur.Next }
	return false
}
func (l *DoublyList) GetBack() string {
	if l.Tail == nil { return "" }
	return l.Tail.Data
}

func (l *DoublyList) toSlice() []string {
	var res []string
	cur := l.Head
	for cur != nil { res = append(res, cur.Data); cur = cur.Next }
	return res
}
func (l *DoublyList) fromSlice(data []string) {
	l.Head, l.Tail, l.Size = nil, nil, 0
	for _, v := range data { l.PushBack(v) }
}

// --- СЕРИАЛИЗАЦИЯ ---
func (l *DoublyList) SaveText(filename string) error {
	file, err := os.Create(filename); if err != nil { return err }; defer file.Close()
	return json.NewEncoder(file).Encode(l.toSlice())
}
func (l *DoublyList) LoadText(filename string) error {
	file, err := os.Open(filename); if err != nil { return err }; defer file.Close()
	var data []string
	if err := json.NewDecoder(file).Decode(&data); err != nil { return err }
	l.fromSlice(data)
	return nil
}
func (l *DoublyList) SaveBinary(filename string) error {
	file, err := os.Create(filename); if err != nil { return err }; defer file.Close()
	return gob.NewEncoder(file).Encode(l.toSlice())
}
func (l *DoublyList) LoadBinary(filename string) error {
	file, err := os.Open(filename); if err != nil { return err }; defer file.Close()
	var data []string
	if err := gob.NewDecoder(file).Decode(&data); err != nil { return err }
	l.fromSlice(data)
	return nil
}
