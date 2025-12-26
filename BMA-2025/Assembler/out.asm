.586

.model flat, stdcall
includelib libucrt.lib
includelib kernel32.lib
includelib "../Debug/StaticLibrary.lib"
ExitProcess PROTO : DWORD 
.stack 4096


 outlich PROTO : DWORD

 outrad PROTO : DWORD

 concat PROTO : DWORD, : DWORD, : DWORD

 poww PROTO : DWORD, : DWORD, : DWORD

 compare PROTO : DWORD, : DWORD, : DWORD

 rnd PROTO : DWORD, : DWORD, : DWORD

 stringlen PROTO : DWORD, : DWORD

 atoii  PROTO : DWORD,  : DWORD

 stringcpy PROTO : DWORD, : DWORD

.const
		newline byte 13, 10, 0
		neg_err byte 'Ошибка: Отрицательный результат', 13, 10, 0
		ovf_err byte 'Ошибка: Переполнение', 13, 10, 0
		LTRL1 byte 'Hello BMA-2025', 0
		LTRL2 dword 10
		LTRL3 byte '10 + 0xA = ', 0
		LTRL4 byte 'Test String', 0
		LTRL5 byte '               ', 0
		LTRL6 byte 'Copied: ', 0
		LTRL7 byte 'Length: ', 0
		LTRL8 byte 'Loop:', 0
		LTRL9 dword 0
		LTRL10 dword 5
		LTRL11 dword 1
		LTRL12 byte ' ', 0
.data
		temp sdword ?
		buffer byte 256 dup(0)
		mainx dword 0
		mainy dword 0
		mainz dword 0
		mains1 dword ?
		mains2 dword ?
		mainlen dword 0
		maini dword 0
.code

;----------- MAIN ------------
main PROC
push offset LTRL1
call outrad

push offset newline
call outrad

push LTRL2

pop ebx
mov mainx, ebx

push LTRL2

pop ebx
mov mainy, ebx

push mainx
push mainy
pop ebx
pop eax
add eax, ebx
jc bk
push eax
jmp ek
bk:
push offset ovf_err
call outrad
push -1
call ExitProcess
ek:

pop ebx
mov mainz, ebx

push offset LTRL3
call outrad

push mainz
call outlich

push offset newline
call outrad

mov mains1, offset LTRL4
mov mains2, offset LTRL5

push mains2
push offset buffer
call stringcpy
mov mains2, eax
push offset LTRL6
call outrad

push mains2
call outrad

push offset newline
call outrad


push mains2
push offset buffer
call stringlen
push eax

pop ebx
mov mainlen, ebx

push offset LTRL7
call outrad

push mainlen
call outlich

push offset newline
call outrad

push offset LTRL8
call outrad

push offset newline
call outrad

push LTRL9

pop ebx
mov maini, ebx
L1:
mov eax, maini
cmp eax, LTRL10
jae L2

push maini
call outlich

push offset LTRL12
call outrad

push maini
push LTRL11
pop ebx
pop eax
add eax, ebx
jc bkp
push eax
jmp ekp
bkp:
push offset ovf_err
call outrad
push -1
call ExitProcess
ekp:

pop ebx
mov maini, ebx
jmp L1
L2:

push offset newline
call outrad

push 0
call ExitProcess
main ENDP
end main
