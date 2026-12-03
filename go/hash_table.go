package main

import (
	"encoding/gob"
	"encoding/json"
	"os"
)

type HashEntry struct {
	Key      string
	Value    string
	Occupied bool
}

type MyHashTable struct {
	Table      []HashEntry
	Capacity   int
	Size       int
	Collisions int
	Method     int // 0 - Linear, 1 - Double
}

func NewHashTable(cap int, method int) *MyHashTable {
	if cap <= 0 {
		cap = 100
	}
	return &MyHashTable{Table: make([]HashEntry, cap), Capacity: cap, Method: method}
}

func (h *MyHashTable) hashFunc(key string) int {
	hash := 0
	for _, c := range key {
		hash = (hash*31 + int(c)) % h.Capacity
	}
	return hash
}

func (h *MyHashTable) hash2Func(key string) int {
	hash := 0
	for _, c := range key {
		hash = hash*17 + int(c)
	}
	return 1 + (hash % (h.Capacity - 1))
}

func (h *MyHashTable) resize() {
	old := h.Table
	h.Capacity *= 2
	h.Table = make([]HashEntry, h.Capacity)
	h.Size = 0
	h.Collisions = 0
	for _, entry := range old {
		if entry.Occupied {
			h.Insert(entry.Key, entry.Value)
		}
	}
}

func (h *MyHashTable) Insert(key, value string) {
	if h.Size >= h.Capacity/2 {
		h.resize()
	}
	collided := false
	if h.Method == 0 {
		idx := h.hashFunc(key)
		for i := 0; i < h.Capacity; i++ {
			newIdx := (idx + i) % h.Capacity
			if !h.Table[newIdx].Occupied {
				h.Table[newIdx] = HashEntry{key, value, true}
				h.Size++
				if collided {
					h.Collisions++
				}
				return
			}
			if h.Table[newIdx].Key == key {
				h.Table[newIdx].Value = value
				return
			}
			collided = true
		}
	} else {
		h1, h2 := h.hashFunc(key), h.hash2Func(key)
		for i := 0; i < h.Capacity; i++ {
			newIdx := (h1 + i*h2) % h.Capacity
			if !h.Table[newIdx].Occupied {
				h.Table[newIdx] = HashEntry{key, value, true}
				h.Size++
				if collided {
					h.Collisions++
				}
				return
			}
			if h.Table[newIdx].Key == key {
				h.Table[newIdx].Value = value
				return
			}
			collided = true
		}
	}
}

func (h *MyHashTable) Get(key string) string {
	if h.Method == 0 {
		idx := h.hashFunc(key)
		for i := 0; i < h.Capacity; i++ {
			newIdx := (idx + i) % h.Capacity
			if !h.Table[newIdx].Occupied {
				return ""
			}
			if h.Table[newIdx].Key == key {
				return h.Table[newIdx].Value
			}
		}
	} else {
		h1, h2 := h.hashFunc(key), h.hash2Func(key)
		for i := 0; i < h.Capacity; i++ {
			newIdx := (h1 + i*h2) % h.Capacity
			if !h.Table[newIdx].Occupied {
				return ""
			}
			if h.Table[newIdx].Key == key {
				return h.Table[newIdx].Value
			}
		}
	}
	return ""
}

func (h *MyHashTable) Remove(key string) {
	if h.Method == 0 {
		idx := h.hashFunc(key)
		for i := 0; i < h.Capacity; i++ {
			newIdx := (idx + i) % h.Capacity
			if !h.Table[newIdx].Occupied {
				return
			}
			if h.Table[newIdx].Key == key {
				h.Table[newIdx].Occupied = false
				h.Size--
				return
			}
		}
	} else {
		h1, h2 := h.hashFunc(key), h.hash2Func(key)
		for i := 0; i < h.Capacity; i++ {
			newIdx := (h1 + i*h2) % h.Capacity
			if !h.Table[newIdx].Occupied {
				return
			}
			if h.Table[newIdx].Key == key {
				h.Table[newIdx].Occupied = false
				h.Size--
				return
			}
		}
	}
}

//СЕРИАЛИЗАЦИЯ И ДЕСЕРИАЛИЗАЦИЯ

type KeyValue struct {
	Key   string
	Value string
}

func (h *MyHashTable) toSlice() []KeyValue {
	var res []KeyValue
	for _, entry := range h.Table {
		if entry.Occupied {
			res = append(res, KeyValue{Key: entry.Key, Value: entry.Value})
		}
	}
	return res
}

func (h *MyHashTable) fromSlice(data []KeyValue) {
	h.Table = make([]HashEntry, h.Capacity)
	h.Size = 0
	h.Collisions = 0
	for _, kv := range data {
		h.Insert(kv.Key, kv.Value)
	}
}

func (h *MyHashTable) SaveText(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	return json.NewEncoder(file).Encode(h.toSlice())
}

func (h *MyHashTable) LoadText(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var data []KeyValue
	if err := json.NewDecoder(file).Decode(&data); err != nil {
		return err
	}
	h.fromSlice(data)
	return nil
}

func (h *MyHashTable) SaveBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	return gob.NewEncoder(file).Encode(h.toSlice())
}

func (h *MyHashTable) LoadBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var data []KeyValue
	if err := gob.NewDecoder(file).Decode(&data); err != nil {
		return err
	}
	h.fromSlice(data)
	return nil
}
