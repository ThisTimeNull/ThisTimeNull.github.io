/* Recommended max cache and object sizes */
#define MAX_CACHE_SIZE 1049000
#define MAX_OBJECT_SIZE 102400
#define MAX_OBJ_NUM ((int)(MAX_CACHE_SIZE / MAX_OBJECT_SIZE))

typedef struct cache_entry_t
{
  char uri[MAXLINE];
  char data[MAX_OBJECT_SIZE];
  int size;
  unsigned long timestamp; // 캐시 사용 시간
} cache_entry_t;

typedef struct cache_t
{
  cache_entry_t entries[MAX_OBJ_NUM];
  int count;
  unsigned long time; // 캐시가 사용된 총 시간(= 캐시가 사용된 횟수)
  pthread_mutex_t lock;
} cache_t;
