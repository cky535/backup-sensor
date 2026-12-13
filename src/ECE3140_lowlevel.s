/*
 * Nils Napp
 * Cornell University
 * All right reserved
 *
 * Jan 2024
 * Ithaca NY
 *
 * This file is part of the ECE3140/CS3420 offering for Spring 2026.
 * If you are not part of this class you should not have access to
 * this file. Do not post, share, or otherwise distribute this file.
 * We will consider it an AI violation if you do.
 */

.section .text
.global loop_3cycles
.type loop_3cycles %function

// Small timing loop to create predictable delays
loop_3cycles:
	SUB R0,#1
	BNE loop_3cycles
	BX LR
