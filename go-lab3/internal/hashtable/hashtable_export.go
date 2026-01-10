package hashtable

// HashTableExport - структура для экспорта данных хеш-таблицы
type HashTableExport struct {
	Items []Item `json:"items"`
	Size  int    `json:"size"`
}

// Export создает структуру для сериализации
func (ht *HashTable) Export() *HashTableExport {
	return &HashTableExport{
		Items: ht.GetAllItems(),
		Size:  ht.Size(),
	}
}

// Import восстанавливает хеш-таблицу из экспортированных данных
func Import(data *HashTableExport) *HashTable {
	// Начальная емкость в 2 раза больше количества элементов
	initialCapacity := len(data.Items) * 2
	if initialCapacity < 16 {
		initialCapacity = 16
	}
	
	ht := NewHashTable(initialCapacity)
	
	for _, item := range data.Items {
		ht.Insert(item.Key, item.Value)
	}
	
	return ht
}
