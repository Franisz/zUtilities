// Supported with union (c) 2020 Union team

// User API for zCList
// Add your methods here

void MoveToFront( T* data ) {
  zCList* previous = this;
  while ( previous->next ) {
    zCList* item = previous->next;
    if ( item->data == data ) {
      // Preserve the engine-owned node and its allocation when reordering.
      previous->next = item->next;
      item->next = next;
      next = item;
      return;
    }
    previous = item;
  }
}
