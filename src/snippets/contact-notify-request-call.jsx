                if(getRole() === "PARENT") {
                    const teacherIds = await findTeachers();
                    
                    for(let i=0; i<teacherIds.length; i++) {
                        await sendFriendRequest(teacherIds[i]);
                    }
                }
