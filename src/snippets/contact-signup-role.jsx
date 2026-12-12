                                {
                                    extraInfo.role === "PARENT" 
                                    ? <ParentRole onChange={(e) => onChange(e)} childNum={childNum} childInfo={childInfo} /> 
                                    : <TeacherRole onChange={(e) => onChange(e)} schoolList={schoolList} childNum={childNum} />
                                }
