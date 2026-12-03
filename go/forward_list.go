package main

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type FNode struct {
	Data string
	Next *FNode
}
type ForwardList struct {
	Head *FNode
	Size int
}

func (l *ForwardList) PushFront(val string) { l.Head = &FNode{Data: val, Next: l.Head}; l.Size++ }
func (l *ForwardList) PushBack(val string) {
	n := &FNode{Data: val}
	if l.Head == nil { l.Head = n } else {
		cur := l.Head
		for cur.Next != nil { cur = cur.Next }
		cur.Next = n
	}
	l.Size++
}
func (l *ForwardList) InsertBeforeAt(index int, val string) error {
	if index < 0 || index > l.Size { return errors.New("out of range") }
	if index == 0 { l.PushFront(val); return nil }
	cur := l.Head
	for i := 0; i < index-1; i++ { cur = cur.Next }
	cur.Next = &FNode{Data: val, Next: cur.Next}
	l.Size++
	return nil
}
func (l *ForwardList) InsertAfterAt(index int, val string) error {
	if index < 0 || index >= l.Size { return errors.New("out of range") }
	cur := l.Head
	for i := 0; i < index; i++ { cur = cur.Next }
	cur.Next = &FNode{Data: val, Next: cur.Next}
	l.Size++
	return nil
}
func (l *ForwardList) InsertBeforeValue(target, val string) {
	if l.Head == nil { return }
	if l.Head.Data == target { l.PushFront(val); return }
	cur := l.Head
	for cur.Next != nil && cur.Next.Data != target { cur = cur.Next }
	if cur.Next != nil { cur.Next = &FNode{Data: val, Next: cur.Next}; l.Size++ }
}
func (l *ForwardList) InsertAfterValue(target, val string) {
	cur := l.Head
	for cur != nil && cur.Data != target { cur = cur.Next }
	if cur != nil { cur.Next = &FNode{Data: val, Next: cur.Next}; l.Size++ }
}
func (l *ForwardList) PopFront() {
	if l.Head == nil { return }
	l.Head = l.Head.Next
	l.Size--
}
func (l *ForwardList) PopBack() {
	if l.Head == nil { return }
	if l.Head.Next == nil { l.Head = nil; l.Size--; return }
	cur := l.Head
	for cur.Next.Next != nil { cur = cur.Next }
	cur.Next = nil
	l.Size--
}
func (l *ForwardList) RemoveAt(index int) error {
	if index < 0 || index >= l.Size { return errors.New("out of range") }
	if index == 0 { l.PopFront(); return nil }
	cur := l.Head
	for i := 0; i < index-1; i++ { cur = cur.Next }
	cur.Next = cur.Next.Next
	l.Size--
	return nil
}
func (l *ForwardList) RemoveByValue(val string) {
	if l.Head == nil { return }
	if l.Head.Data == val { l.PopFront(); return }
	cur := l.Head
	for cur.Next != nil && cur.Next.Data != val { cur = cur.Next }
	if cur.Next != nil { cur.Next = cur.Next.Next; l.Size-- }
}
func (l *ForwardList) RemoveAllByValue(val string) {
	for l.Head != nil && l.Head.Data == val { l.PopFront() }
	if l.Head == nil { return }
	cur := l.Head
	for cur.Next != nil {
		if cur.Next.Data == val { cur.Next = cur.Next.Next; l.Size-- } else { cur = cur.Next }
	}
}
func (l *ForwardList) RemoveBeforeValue(target string) {
	if l.Head == nil || l.Head.Data == target { return }
	if l.Head.Next != nil && l.Head.Next.Data == target { l.PopFront(); return }
	cur := l.Head
	for cur.Next != nil && cur.Next.Next != nil && cur.Next.Next.Data != target { cur = cur.Next }
	if cur.Next != nil && cur.Next.Next != nil { cur.Next = cur.Next.Next; l.Size-- }
}
func (l *ForwardList) RemoveAfterValue(target string) {
	cur := l.Head
	for cur != nil && cur.Data != target { cur = cur.Next }
	if cur != nil && cur.Next != nil { cur.Next = cur.Next.Next; l.Size-- }
}
func (l *ForwardList) Find(val string) bool {
	cur := l.Head
	for cur != nil { if cur.Data == val { return true }; cur = cur.Next }
	return false
}

// Вспомогательный метод для сбора данных
func (l *ForwardList) toSlice() []string {
	var res []string
	cur := l.Head
	for cur != nil { res = append(res, cur.Data); cur = cur.Next }
	return res
}
func (l *ForwardList) fromSlice(data []string) {
	l.Head = nil
	l.Size = 0
	for _, v := range data { l.PushBack(v) }
}

// --- СЕРИАЛИЗАЦИЯ ---
func (l *ForwardList) SaveText(filename string) error {
	file, err := os.Create(filename); if err != nil { return err }; defer file.Close()
	return json.NewEncoder(file).Encode(l.toSlice())
}
func (l *ForwardList) LoadText(filename string) error {
	file, err := os.Open(filename); if err != nil { return err }; defer file.Close()
	var data []string
	if err := json.NewDecoder(file).Decode(&data); err != nil { return err }
	l.fromSlice(data)
	return nil
}
func (l *ForwardList) SaveBinary(filename string) error {
	file, err := os.Create(filename); if err != nil { return err }; defer file.Close()
	return gob.NewEncoder(file).Encode(l.toSlice())
}
func (l *ForwardList) LoadBinary(filename string) error {
	file, err := os.Open(filename); if err != nil { return err }; defer file.Close()
	var data []string
	if err := gob.NewDecoder(file).Decode(&data); err != nil { return err }
	l.fromSlice(data)
	return nil
}
