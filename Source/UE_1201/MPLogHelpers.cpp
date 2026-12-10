#include "MPLogHelpers.h"

/*
 RPC

 Server          서버 <- 대쉬 요청 <- 클라이언트(대쉬키)
 Client          서버 -> 코인 연출 요청 -> 클라이언트 (코인 연출)
 NetMulticast    서버 -> 소리 재생 -> 여러개의 클라이언트 모두 소리를 재생

 UFUNCTION(Server      ,   Reliable) / 클라 호출 / 서버 실행
 UFUNCTION(Client      ,   Reliable) / 서버 호출 / 해당 액터를 소유한 클라이언트 호출 
 UFUNCTION(NetMulticast, Unreliable) / 서버 호출 / 서버 + 모든 클라이언트
 Unreliable : 유실가능
 Reliable : 도착보장
*/