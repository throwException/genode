/*
 *  \brief  VFS plugin interface implementation
 *  \author Stefan Toeni
 *  \date   2022-12-20
 */

/* Genode includes */
#include <vfs/file_system_factory.h>
#include <vfs/single_file_system.h>

/* Local includes */
#include "service.h"


/**************************
 ** VFS plugin interface **
 **************************/


extern "C" Vfs::File_system_factory *vfs_file_system_factory(void)
{
	struct Factory : Vfs::File_system_factory
	{
		Vfs::File_system *create(Vfs::Env &vfs_env,
		                         Genode::Xml_node node) override
		{
			try {
				auto *vfs = new (vfs_env.alloc()) Vfs_dummy::Dummy_file_system(vfs_env, node);
				return reinterpret_cast<Vfs::File_system*>(vfs);
			} catch (...) {
				Genode::error("could not create 'Dummy vfs'");
			}
			return nullptr;
		}
	};
	static Factory factory;
	return &factory;
}
