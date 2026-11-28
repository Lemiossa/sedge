/*
 * string.c
 * Criado por Matheus Leme da Silva
 * */
#include <string.h>
#include <types.h>

// Copia n bytes de src para dst
void memcpy(void *dst, const void *src, size_t n) {
	if (!dst || !src)
		return;

	uint8_t *from = (uint8_t *)src;
	uint8_t *to = (uint8_t *)dst;

	for (size_t i = 0; i < n; i++)
		to[i] = from[i];
}

// Preenche n bytes com o valor c em dst
void memset(void *dst, int c, size_t n) {
	if (!dst)
		return;

	uint8_t b = (uint8_t)c;

	uint8_t *p = (uint8_t *)dst;
	for (size_t i = 0; i < n; i++)
		p[i] = b;
}

// Compara n bytes de duas regiões da memória
// Retorna a diferença
int memcmp(const void *s1, const void *s2, size_t n) {
	const unsigned char *a = s1;
	const unsigned char *b = s2;

	while (n--) {
		if (*a != *b)
			return *a - *b;

		a++;
		b++;
	}

	return 0;
}

const char CHARS[] = "0123456789ABCDEF";
const char chars[] = "0123456789abcdef";

// Transforma um número em sua representação ascii com uma base desejada
// Por segurança, o buffer de saída deve ter 66 bytes de tamanho. 64 de números,
// 65 pra um possível sinal e 66 para caso tudo seja usado e ele precise de um
// null terminator ou seja:
//   out: deve ter 66 bytes
//   base: deve ser de 2 a 16
//   num: deve ser absoluto
//   signal: deve indicar se tem '-' ou não
//   upper: se !0, caracteres serão em maiúsculo
int itoa(char *out, uint64_t base, uint64_t num, int signal, int upper,
		 uint32_t zero_pad) {
	if (base < 2 || base > 16)
		return 0;

	const char *chs = upper ? CHARS : chars;

	char buffer[66];
	int index = 0;
	int len = 0;

	if (num == 0) {
		buffer[index++] = '0';
	} else {
		while (num > 0) {
			buffer[index++] = chs[num % base];
			num /= base;
		}
	}

	if (signal)
		buffer[index++] = '-';

	len = index;

	uint32_t padding = zero_pad > (uint32_t)len ? zero_pad - len : 0;

	int pos = 0;

	// Sinal
	if (signal)
		out[pos++] = '-';

	// Padding
	for (uint32_t i = 0; i < padding; i++)
		out[pos++] = '0';

	// Número
	int start = signal ? index - 2 : index - 1;

	for (int i = start; i >= 0; i--)
		out[pos++] = buffer[i];

	out[pos] = '\0';

	return pos;
}

// Retorna o tamanho de uma string
size_t strlen(const char *str) {
	size_t len = 0;

	while (str[len])
		len++;

	return len;
}

// Compara as duas strings até o fim da primeira
// Retorna a diferença
int strcmp(const char *s1, const char *s2) {
	while (*s1 && (*s1 == *s2)) {
		s1++;
		s2++;
	}

	return (unsigned char)*s1 - (unsigned char)*s2;
}

// Compara n bytes de duas strings
// Retorna a diferença
int strncmp(const char *s1, const char *s2, size_t n) {
	while (n && *s1 && (*s1 == *s2)) {
		s1++;
		s2++;
		n--;
	}

	if (!n)
		return 0;

	return (unsigned char)*s1 - (unsigned char)*s2;
}

// Encontra a primeira ocorrência de caractere em uma string
// Retorna um ponteiro para ela
char *strchr(const char *str, int ch) {
	if (!str)
		return NULL;
	const char *p = str;
	while (*p && *p != ch)
		p++;
	if (*p != ch)
		return NULL;
	return (char *)p;
}

// Copia uma string até \0 incluindo o \0
void strcpy(char *dst, const char *src) {
	if (!dst || !src)
		return;
	while (*src)
		*dst = *src++;
	*dst = 0;
}

// Copia uma string até \0 ou chegar em n
// Caso src acabe antes de dst, ele escreve o resto de dst com \0
void strncpy(char *dst, const char *src, size_t n) {
	if (!dst || !src || n == 0)
		return;
	for (size_t i = 0; i < n; i++) {
		if (src[i])
			dst[i] = src[i];
		else
			dst[i] = 0;
	}
}
