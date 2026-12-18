int cache_find(cache_t *cache, char *uri, char *data, int *size)
{
  pthread_mutex_lock(&(cache->lock));

  for(int i=0; i < cache->count; i++)
  {
    // 캐시 히트
    if(strcmp(cache->entries[i].uri, uri) == 0)
    {
      // 캐시된 데이터를 복사하고 대입
      memcpy(data, cache->entries[i].data, cache->entries[i].size);
      *size = cache->entries[i].size;
      cache->time += 1;
      cache->entries[i].timestamp = cache->time; // 캐시 사용 시간 업데이트(LRU 갱신)

      pthread_mutex_unlock(&(cache->lock));
      return 1;
    }
  }

  pthread_mutex_unlock(&(cache->lock));
  return 0; // 캐시 미스
}
