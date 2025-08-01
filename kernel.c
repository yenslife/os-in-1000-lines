typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef uint32_t size_t;

// __bbs, __bbs_end, __stack_top 都是定義在 linter script 的 symbol
// extern 表示該變數在其他地方被定義，這裡只是引用它們
// 可以參考 https://shengyu7697.github.io/cpp-extern/ 的介紹
// 這邊只是要取得 symbol 的地址，所以用 char 類型也沒差
// 若直接用 extern char __bbs，表示在 __bbs offset 為 0 的「值」
// 所以這邊用 [] 來宣告可以確保這些變數回傳的是位址
// TODO: 看懂 ./run.sh 後使用 disassemble 的指令

extern char __bss[], __bss_end[], __stack_top[]; 

/* 編譯器太聰明了，我告訴編譯器不要 inline 這個函式，
 * 所以 disassemble 時可以觀察到 jal <my_memset> 這樣的指令
 * 純粹是觀察用，之後我應該會把他註解掉
 * */
// __attribute__((noinline)) 
void *my_memset(void *buf, char c, size_t n) {
	uint8_t *p = (uint8_t *) buf;
	while (n--) *p++ = c;
	return buf;
}

void kernel_main(void) {
	my_memset(__bss, 0, (size_t)(__bss_end) - (size_t)__bss);
	
	for(;;);
}

#if defined(__APPLE__) && defined(__MACH__) /* MacOS 的 Clang 編譯器 */
	#define BOOT_SECTION __attribute__((section("__TEXT, .text.boot"))) /* Mach-O 格式 */
#elif defined(__linux__) || defined(__unix__) || defined(__riscv__)
	#define BOOT_SECTION __attribute__((section(".text.boot")))
#else
	#define BOOT_SECTION
#endif

BOOT_SECTION /* 告訴編譯器這個函式要放在哪一個 section */
__attribute__((naked)) /* 告訴編譯器不要產生額外的程式碼 */
void boot(void) {
	__asm__ __volatile__ (
		"mv sp, %[stack_top]\n" /* 設定 stack pointer */
		"j kernel_main\n" /* 跳到 kernel_main 函式 */
		: // no output
		: [stack_top] "r" (__stack_top) // pass stack top address as %[stack_top]
	);
}
