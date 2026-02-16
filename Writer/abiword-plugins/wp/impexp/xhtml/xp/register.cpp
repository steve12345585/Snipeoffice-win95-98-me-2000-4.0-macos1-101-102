/* -*- mode: C++; tab-width: 4; c-basic-offset: 4; -*- */

/* AbiWord
 * Copyright (C) 1998-2003 AbiSource, Inc.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  
 * 02111-1307, USA.
 */


#include "xap_Module.h"

#ifdef XHTML_MULTIPART_SUPPORTED
#include "ie_imp_MHT.h"
#endif
#ifdef XHTML_HTML_TIDY_SUPPORTED
#include "tidyImporter.h"
#endif
#ifdef XHTML_HTML_XML2_SUPPORTED
#include "ie_imp_HTML.h"
#endif

ABI_PLUGIN_DECLARE("HTML")

/* we use a reference-counted sniffer
 */

#ifdef XHTML_MULTIPART_SUPPORTED
static IE_Imp_MHT_Sniffer * m_mht_sniffer = 0;
#endif

#ifdef XHTML_HTML_TIDY_SUPPORTED
static IE_Imp_Tidy_Sniffer * m_tidy_sniffer = 0;
#endif

#ifdef XHTML_HTML_XML2_SUPPORTED
static IE_Imp_HTML_Sniffer * m_xml2_sniffer = 0;
#endif

ABI_FAR_CALL
int abi_plugin_register (XAP_ModuleInfo * mi)
{
#ifdef XHTML_MULTIPART_SUPPORTED
	if (!m_mht_sniffer)
	{
		m_mht_sniffer = new IE_Imp_MHT_Sniffer ();
	}
	else
	{
		m_mht_sniffer->ref();
	}
#endif
#ifdef XHTML_HTML_TIDY_SUPPORTED
	if (!m_tidy_sniffer)
	{
		m_tidy_sniffer = new IE_Imp_Tidy_Sniffer ();
	}
	else
	{
		m_tidy_sniffer->ref();
	}
#endif
#ifdef XHTML_HTML_XML2_SUPPORTED
	if (!m_xml2_sniffer)
	{
		m_xml2_sniffer = new IE_Imp_HTML_Sniffer ();
	}
	else
	{
		m_xml2_sniffer->ref();
	}
#endif

	mi->name = "Multipart HTML Importer";
	mi->desc = "Import Multipart HTML Documents";
	mi->version = ABI_VERSION_STRING;
	mi->author = "Abi the Ant";
	mi->usage = "No Usage";

#ifdef XHTML_MULTIPART_SUPPORTED
	IE_Imp::registerImporter (m_mht_sniffer);
#endif
#ifdef XHTML_HTML_TIDY_SUPPORTED
	IE_Imp::registerImporter (m_tidy_sniffer);
#endif
#ifdef XHTML_HTML_XML2_SUPPORTED
	IE_Imp::registerImporter (m_xml2_sniffer);
#endif
	return 1;
}

ABI_FAR_CALL
int abi_plugin_unregister (XAP_ModuleInfo * mi)
{
	mi->name = 0;
	mi->desc = 0;
	mi->version = 0;
	mi->author = 0;
	mi->usage = 0;

#ifdef XHTML_MULTIPART_SUPPORTED
	if (m_mht_sniffer)
		{
			IE_Imp::unregisterImporter (m_mht_sniffer);
			if (!m_mht_sniffer->unref ())
				m_mht_sniffer = 0;
		}
#endif
#ifdef XHTML_HTML_TIDY_SUPPORTED
	if (m_tidy_sniffer)
		{
			IE_Imp::unregisterImporter (m_tidy_sniffer);
			if (!m_tidy_sniffer->unref ())
				m_tidy_sniffer = 0;
		}
#endif
#ifdef XHTML_HTML_TIDY_SUPPORTED
	if (m_xml2_sniffer)
		{
			IE_Imp::unregisterImporter (m_xml2_sniffer);
			if (!m_xml2_sniffer->unref ())
				m_xml2_sniffer = 0;
		}
#endif
	return 1;
}

ABI_FAR_CALL
int abi_plugin_supports_version (UT_uint32 major, UT_uint32 minor, UT_uint32 release)
{
  return 1;
}
