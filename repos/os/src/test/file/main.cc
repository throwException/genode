#include <libc/component.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

void Libc::Component::construct(Libc::Env&)
{
	char const* filename = "/test/dummy";

	Libc::with_libc([filename] {
		char const* text = "hello world";
		int fd = ::open(filename, O_CREAT | O_RDWR);
		if (fd < 0) {
			Genode::error("failed to open for write");
			throw -1;
		}
		size_t written = ::write(fd, text, strlen(text));
		if (written < strlen(text)) {
			Genode::error("failed to write");
			throw -1;
		}
		::close(fd);
	});

	Libc::with_libc([filename] {
		int fd = ::open(filename, O_RDONLY);
		if (fd < 0) {
			Genode::error("failed to open for read");
			throw -1;
		}
		char buffer[1024];
		memset(buffer, 0, sizeof(buffer));
		size_t readed = ::read(fd, buffer, sizeof(buffer));
		if (readed < 1) {
			Genode::error("failed to read");
			throw -1;
		}
		Genode::log((char const*)buffer);
		::close(fd);
	});
}
