/* boot 這個 function 是進入點 */
ENTRY(boot)

SECTIONS {
	/* . 表示目前的位址 */
	. = 0x80200000; /* 設定起始地址 */

	/* TODO: 弄懂這邊到底在幹嘛、註解筆記 */

	/* code of the program */
	.text :{
		KEEP(*(.text.boot)); /* 這邊都會在開頭 */
		*(.text .text.*);
	}

	/* read only data */
	.rodata : ALIGN(4) {
		*(.rodata .rodata.*);
	}

	/* read/write data */
	.data : ALIGN(4) {
		*(.data .data.*);
	}

	/* This section contains read/write data with an initial value of zero. */
	/* bbs 表示 block started by symbol */
	.bss : ALIGN(4) {
		__bss = .; /* 將當下的位址記錄到 __bss */
		*(.bss .bss.* .sbss .sbss.*);
		__bss_end = .;
	}

	/* kernel stack */
	. = ALIGN(4);
	. +=  128 * 1024; /* 128KB for stack */
	__stack_top = .;
}
