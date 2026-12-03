package main

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type MyArray struct {
	data []string
}

// Базовые методы
func (a *MyArray) PushBack(val string) { a.data = append(a.data, val) }
func (a *MyArray) InsertAt(index int, val string) error {
	if index < 0 || index > len(a.data) { return errors.New("out of range") }
	a.data = append(a.data[:index], append([]string{val}, a.data[index:]...)...)
	return nil
}
func (a *MyArray) RemoveAt(index int) error {
	if index < 0 || index >= len(a.data) { return errors.New("out of range") }
	a.data = append(a.data[:index], a.data[index+1:]...)
	return nil
}
func (a *MyArray) RemoveByValue(val string) {
	for i, v := range a.data {
		if v == val { a.RemoveAt(i); return }
	}
}
func (a *MyArray) UpdateAt(index int, val string) error {
	if index < 0 || index >= len(a.data) { return errors.New("out of range") }
	a.data[index] = val
	return nil
}
func (a *MyArray) Get(index int) (string, error) {
	if index < 0 || index >= len(a.data) { return "", errors.New("out of range") }
	return a.data[index], nil
}
func (a *MyArray) Length() int { return len(a.data) }

//ТЕКСТОВАЯ СЕРИАЛИЗАЦИЯ (JSON)

func (a *MyArray) SaveText(filename string) error {
	file, err := os.Create(filename)
	if err != nil { return err }
	defer file.Close()
	encoder := json.NewEncoder(file)
	return encoder.Encode(a.data)
}

func (a *MyArray) LoadText(filename string) error {
	file, err := os.Open(filename)
	if err != nil { return err }
	defer file.Close()
	decoder := json.NewDecoder(file)
	return decoder.Decode(&a.data)
}

//БИНАРНАЯ СЕРИАЛИЗАЦИЯ (GOB)

func (a *MyArray) SaveBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil { return err }
	defer file.Close()
	encoder := gob.NewEncoder(file)
	return encoder.Encode(a.data)
}

func (a *MyArray) LoadBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil { return err }
	defer file.Close()
	decoder := gob.NewDecoder(file)
	return decoder.Decode(&a.data)
}
