/*
 *  \brief  VFS plugin interface implementation
 *  \author Stefan Thoeni
 *  \date   2022-12-20
 */

#ifndef _VFS__SERVICE_H_
#define _VFS__SERVICE_H_

/* Genode includes */
#include <vfs/env.h>
#include <vfs/file_system.h>
#include <vfs/single_file_system.h>
#include <libc/component.h>
#include <fcntl.h>
#include <unistd.h>

namespace Vfs_dummy {

	using namespace Genode;
	using namespace Vfs;

	class Dummy_file_system;
}

class Vfs_dummy::Dummy_file_system: public Single_file_system
{
private:
	class Dummy_handle: public Single_vfs_handle
	{
	private:
		/*
		 * Noncopyable
		 */
		Dummy_handle(Dummy_handle const &);
		Dummy_handle &operator = (Dummy_handle const &);

	public:

		Dummy_handle(Directory_service &ds,
		             File_io_service   &fs,
		             Genode::Allocator &alloc)
		: Single_vfs_handle(ds, fs, alloc, 0)
		{
		}

		Read_result read(char * buffer, file_size size,
		                 file_size &out_count) override
		{
			Libc::with_libc([this, &buffer, &size, &out_count] {
				int fd = ::open("/test/file", O_RDONLY);
				out_count = ::read(fd, buffer, size);
				::close(fd);
			});
			return Read_result::READ_OK;
		}

		Write_result write(char const * buffer, file_size size,
		                   file_size &out_count) override
		{
			Libc::with_libc([this, &buffer, &size, &out_count] {
				int fd = ::open("/test/file", O_CREAT | O_WRONLY);
				out_count = ::write(fd, buffer, size);
				::close(fd);
			});
			return Write_result::WRITE_OK;
		}

		bool read_ready() const override
		{
			return true;
		}

		bool write_ready() const override
		{
			return true;
		}
	};

	Vfs::Env& _env;

public:
	/**
	 * Constructor
	 *
	 * The 'config' XML node (that points to its content) is stored within
	 * the object after construction time. The underlying backing store
	 * must be kept in tact during the lifefile of the object.
	 */
	Dummy_file_system(Vfs::Env& vfs_env, Genode::Xml_node config)
	:
		Single_file_system(Vfs::Node_type::TRANSACTIONAL_FILE, name(),
		                   Node_rwx::rw(), config),
		_env { vfs_env }
	{
	}

	Dummy_file_system(Dummy_file_system const &) = delete;
	Dummy_file_system &operator=(Dummy_file_system const &) = delete;

	static char const *name()   { return "dummy"; }
	char const *type() override { return "dummy"; }

	/********************************
	 ** Directory service interface **
	 ********************************/

	Open_result open(char const  *path, unsigned,
	                 Vfs_handle **out_handle,
	                 Allocator   &alloc) override
	{
		if (!_single_file(path)) {
			return OPEN_ERR_UNACCESSIBLE;
		}

		try {
			*out_handle = new (alloc) Dummy_handle(*this, *this, alloc);
			return OPEN_OK;
		}
		catch (Genode::Out_of_ram)  { return OPEN_ERR_OUT_OF_RAM; }
		catch (Genode::Out_of_caps) { return OPEN_ERR_OUT_OF_CAPS; }
	}

	Stat_result stat(char const *path, Stat &out) override
	{
		Stat_result const result = Single_file_system::stat(path, out);
		out.size = 0;
		return result;
	}
};

#endif /* _VFS__SERVICE_H_ */
