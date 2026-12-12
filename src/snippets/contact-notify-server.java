    @Operation(summary = "데이터 변동 알림(부모의 친구추가 요청)")
    @PostMapping("/send-data/{teacherUserId}")
    public ResponseEntity<?> sendData(@PathVariable Long teacherUserId, @RequestBody Map<String, Long> requestBody) {
        Long parentUserId = requestBody.get("parentUserId");
        Optional<Parent> parentOptional = parentRepository.findByUserId(parentUserId);
        if (parentOptional.isPresent()) {
            Parent parent = parentOptional.get();
            String parentName = parent.getUser().getName();

            Map<String, Object> eventData = new HashMap<>();
            eventData.put("parentName", parentName);
            eventData.put("parentId", parent.getUser().getId());

            notificationService.notify(teacherUserId, eventData);
            return ResponseEntity.ok().build();
        } else {
            return ResponseEntity.notFound().build();
        }
    }
