# Assembly to C Code Mapping

This document shows the x86-64 assembly code with inline comments indicating the corresponding C source code.

---

## Data Section - String Constants

```assembly
	.file	"main.c"                      
	.text
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"Enter a password: "              # String constant for prompt
.LC1:
	.string	"%s"                              # Format string for scanf
.LC2:
	.string	"\nPassword Strength Result:"     # Output header
.LC3:
	.string	"-------------------------"       # Output separator
.LC4:
	.string	"Strength: WEAK"                  # Weak password message
.LC5:
	.string	"Strength: MODERATE"              # Moderate password message
.LC6:
	.string	"Strength: STRONG"                # Strong password message
```

---

## Main Function - Function Prologue

```assembly
	.text
	.globl	main
	.type	main, @function
main:
.LFB37:
	.cfi_startproc
	endbr64                                   # Security: Indirect branch tracking
	pushq	%rbx                              # Save rbx register (callee-saved)
	.cfi_def_cfa_offset 16
	.cfi_offset 3, -16
	subq	$112, %rsp                        # char password[100]; - Allocate 112 bytes on stack
	.cfi_def_cfa_offset 128
	movq	%fs:40, %rax                      # Stack canary for security
	movq	%rax, 104(%rsp)                   # Store canary at top of stack frame
	xorl	%eax, %eax                        # Clear eax
```

---

## Input Section - printf and scanf

```assembly
	leaq	.LC0(%rip), %rsi              # printf("Enter a password: ");
	movl	$2, %edi                      # printf argument (stderr/stdout flag)
	call	__printf_chk@PLT              # Call printf
	movq	%rsp, %rsi                    # scanf("%s", password);
	leaq	.LC1(%rip), %rdi              # Load format string "%s"
	movl	$0, %eax                      # Clear eax (required before varargs)
	call	__isoc99_scanf@PLT            # Call scanf
```

---

## Variable Initialization

```assembly
	movl	$0, %r8d                      # int hasSpecial = 0;
	movl	$0, %r9d                      # int hasDigit = 0;
	movl	$0, %edi                      # int hasLower = 0;
	movl	$0, %esi                      # int hasUpper = 0;
	movl	$0, %edx                      # int i = 0; (also used as loop counter)
	jmp	.L2                               # Jump to loop condition
```

---

## Character Checking Loop

```assembly
.L10:                                         # if(c >= 'A' && c <= 'Z') {
	movl	$1, %esi                      #     hasUpper = 1;
.L3:                                          # }
	addl	$1, %edx                      # i++; (increment loop counter)
.L2:                                          # while(password[i] != '\0') {
	movslq	%edx, %rax                    #     (extend i to 64-bit)
	movzbl	(%rsp,%rax), %eax             #     char c = password[i];
	testb	%al, %al                      #     (test if c == '\0')
	je	.L15                              #     if c == '\0', exit loop
	leal	-65(%rax), %ecx               #     if(c >= 'A' && c <= 'Z') {
	cmpb	$25, %cl                      #     (check if c-'A' <= 25)
	jbe	.L10                              #     jump to hasUpper = 1
	leal	-97(%rax), %ecx               #     else if(c >= 'a' && c <= 'z') {
	cmpb	$25, %cl                      #     (check if c-'a' <= 25)
	jbe	.L11                              #     jump to hasLower = 1
	subl	$48, %eax                     #     else if(c >= '0' && c <= '9') {
	cmpb	$9, %al                       #     (check if c-'0' <= 9)
	ja	.L12                              #     if > 9, jump to hasSpecial
	movl	$1, %r9d                      #     hasDigit = 1;
	jmp	.L3                               #     jump to i++
.L11:                                         # else if(c >= 'a' && c <= 'z') {
	movl	$1, %edi                      #     hasLower = 1;
	jmp	.L3                               #     jump to i++
.L12:                                         # else {
	movl	$1, %r8d                      #     hasSpecial = 1;
	jmp	.L3                               # }
```

---

## Length Check and Score Calculation

```assembly
.L15:                                         # } (end of while loop, length = i)
	cmpl	$7, %edx                      # if(length >= 8) {
	jg	.L13                              #     (if length > 7, i.e., >= 8)
	movl	$0, %eax                      #     score = 0; (if length < 8)
.L5:
	leal	(%rsi,%rax), %ebx             # score = score + hasUpper + hasLower + hasDigit + hasSpecial;
	addl	%edi, %ebx                    # (ebx = hasUpper + score)
	addl	%r9d, %ebx                    # (ebx += hasDigit)
	addl	%r8d, %ebx                    # (ebx += hasSpecial)
```

---

## Output Section - Print Results

```assembly
	leaq	.LC2(%rip), %rdi              # printf("\nPassword Strength Result:\n");
	call	puts@PLT                      # Call puts
	leaq	.LC3(%rip), %rdi              # printf("-------------------------\n");
	call	puts@PLT                      # Call puts
	cmpl	$2, %ebx                      # if(score < 3) {
	jle	.L16                              #     (if score <= 2)
	cmpl	$4, %ebx                      # else if(score < 5) {
	jg	.L8                               #     (if score > 4, jump to STRONG)
	leaq	.LC5(%rip), %rdi              #     printf("Strength: MODERATE\n");
	call	puts@PLT                      # }
```

---

## Function Epilogue and Return

```assembly
.L7:                                          # (common exit point)
	movq	104(%rsp), %rax               # Check stack canary
	subq	%fs:40, %rax                  # Compare with original canary
	jne	.L17                              # If changed, call stack_chk_fail
	movl	$0, %eax                      # return 0;
	addq	$112, %rsp                    # Deallocate stack space
	.cfi_remember_state
	.cfi_def_cfa_offset 16
	popq	%rbx                          # Restore rbx
	.cfi_def_cfa_offset 8
	ret                                   # Return from main
```

---

## Additional Code Paths

```assembly
.L13:                                         # if(length >= 8) {
	.cfi_restore_state
	movl	$1, %eax                      #     score = score + 1;
	jmp	.L5                               # } (continue to score calculation)
.L16:                                         # if(score < 3) {
	leaq	.LC4(%rip), %rdi              #     printf("Strength: WEAK\n");
	call	puts@PLT                      # }
	jmp	.L7                               # (jump to common exit)
.L8:                                          # else {
	leaq	.LC6(%rip), %rdi              #     printf("Strength: STRONG\n");
	call	puts@PLT                      # }
	jmp	.L7                               # (jump to common exit)
.L17:                                         # Stack protection error handler
	call	__stack_chk_fail@PLT          # Call stack check failure
```

---

## Metadata and End

```assembly
	.cfi_endproc
.LFE37:
	.size	main, .-main
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
```

---

## Register Usage Summary

| Register | C Variable    | Purpose                          |
|----------|---------------|----------------------------------|
| %edx     | i             | Loop counter                     |
| %esi     | hasUpper      | Uppercase character flag         |
| %edi     | hasLower      | Lowercase character flag         |
| %r9d     | hasDigit      | Digit character flag             |
| %r8d     | hasSpecial    | Special character flag           |
| %ebx     | score         | Final password strength score    |
| %eax     | temporary     | Character being tested           |
| %rsp     | password[100] | Base address of password array   |
