void cache_insert(cache_t *cache, char *uri, char *data, int size)
{
  pthread_mutex_lock(&(cache->lock));

  // 데이터(객체) 사이즈가 너무 크면 삽입 안 하고 종료
  if(size > MAX_OBJECT_SIZE)
  {
    pthread_mutex_unlock(&(cache->lock));
    return;
  }

  // 최대 데이터 객체 개수보다 많으면 evict(축출) 수행
  if(cache->count >= MAX_OBJ_NUM)
  {
    cache_evict(cache);
  }

  // 새로운 엔트리 추가
  strcpy(cache->entries[cache->count].uri, uri);
  memcpy(cache->entries[cache->count].data, data, size);
  cache->entries[cache->count].size = size;
  cache->time += 1;
  cache->entries[cache->count].timestamp = cache->time;
  cache->count += 1;

  pthread_mutex_unlock(&(cache->lock));
  return;
}

void cache_evict(cache_t *cache)
{
  // LRU(Least Recently Used) 알고리즘(= 가장 오랫동안 참조되지 않은 부분을 교체하는 알고리즘)에 따라 엔트리 제거
  int lru = 0;

  // 제거할 엔트리 찾아내기(순차탐색)
  for(int i=1; i < cache->count; i++)
  {
    if(cache->entries[i].timestamp < cache->entries[lru].timestamp)
    {
      lru = i;
    }
  }

  // 엔트리 제거 및 앞으로 당기기
  for(int i = lru; i < cache->count - 1; i++)
  {
    cache->entries[i] = cache->entries[i + 1];
  }

  cache->count -= 1;
}