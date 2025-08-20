// ShapeDlgBar.cpp : implementation file
//

#include "stdafx.h"
#include "U7Explorer.h"
#include "ShapeDlgBar.h"
#include "MapComponent.h"

// CShapeDlgBar dialog

IMPLEMENT_DYNAMIC(CShapeDlgBar, cdxCDynamicBarDlg)
CShapeDlgBar::CShapeDlgBar(CWnd* pParent /*=NULL*/)
	: cdxCDynamicBarDlg(CShapeDlgBar::IDD, pParent)
{
	m_pShapeFile = NULL;
}

CShapeDlgBar::~CShapeDlgBar()
{
}

void CShapeDlgBar::DoDataExchange(CDataExchange* pDX)
{
	cdxCDynamicBarDlg::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, m_cbGroup);
	DDX_Control(pDX, IDC_LIST1, m_lbShape);
}


BEGIN_MESSAGE_MAP(CShapeDlgBar, cdxCDynamicBarDlg)
	ON_CBN_SELCHANGE(IDC_COMBO1, OnCbnSelchangeGroup)
END_MESSAGE_MAP()

BEGIN_DYNAMIC_MAP(CShapeDlgBar, cdxCDynamicDialog)
	DYNAMIC_MAP_ENTRY_EX(IDC_COMBO1, 0, 0, 100, 0 )
	DYNAMIC_MAP_ENTRY_EX(IDC_LIST1,	 0, 0, 100, 100 )
END_DYNAMIC_MAP()

// CShapeDlgBar message handlers
const char* ShapeClassName[] =
{
	"unusable",			// Trees.
	"unknown 1",
	"quality",
	"quantity",			// Can have more than 1:  coins, arrs.
	"has_hp",			// Breakable items (if hp != 0, that is)
	"quality_flags",	// Item quality is set of flags: Bit 3 = okay-to-take.
	"container",
	"hatchable",		// Eggs, traps, moongates.
    "spellbook",
	"barge",
	"unknown 10"
	"virtue_stone",
	"monster",			// Non-human's.
	"human",			// Human NPC's.
	"building",			// Roof, window, mountain.
	"unknown 15",
};

void CShapeDlgBar::UpdateInfo( CShapeFile* pFile, RGBQUAD* prgb, SHPINF* pInfo )
{
	m_pShapeFile = pFile;
	m_pShapeInfo = pInfo;
	m_cbGroup.ResetContent();

	CString strName, strTmp;
	for ( int i = 0; i < m_pShapeFile->ShapeCount(); i++ ) {
		const CShape* pShape = &m_pShapeFile->Shape(i);
		strName.Format( _T("Group %4d (%2d frames)"), i, pShape->FrameCount() );
		if ( pInfo != NULL ) {
			strTmp.Format( _T(" %-16s DIM(%2d,%2d,%2d) %s,%s%s"),
				ObjName(i),
				pInfo->tfas[i].shape_xsize+1,
				pInfo->tfas[i].shape_ysize+1,
				pInfo->tfas[i].shape_height,
				ShapeClassName[pInfo->tfas[i].shape_class],
				pInfo->tfas[i].is_animated ? "animated," : "",
				pInfo->Occlude(i) ? "occlude" : "" );
			strName += strTmp;
		}
		m_cbGroup.AddString(strName);
	}

	m_lbShape.Init(prgb);
}

BOOL CShapeDlgBar::OnInitDialog()
{
	cdxCDynamicBarDlg::OnInitDialog();

	// TODO:  Add extra initialization here
	m_cbGroup.SetFont( CFont::FromHandle((HFONT)GetStockObject(ANSI_FIXED_FONT)) );

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CShapeDlgBar::OnCbnSelchangeGroup()
{
	m_lbShape.ResetContent();

	int nCurSel = m_cbGroup.GetCurSel();

	const CShape* pShape = &m_pShapeFile->Shape(nCurSel);

	CString str;
	for ( int i = 0; i < pShape->FrameCount(); i++ ) {
		m_lbShape.AddString((LPCTSTR)&pShape->Frame(i));
	}

	if ( m_pShapeInfo ) {
		m_lbShape.SetInfo(
			m_pShapeInfo->tfas[nCurSel].shape_xsize+1,
			m_pShapeInfo->tfas[nCurSel].shape_ysize+1,
			m_pShapeInfo->tfas[nCurSel].shape_height );
	}
	else {
		m_lbShape.SetInfo( 0, 0, 0 );
	}
}

void CShapeDlgBar::SetGroup( int index )
{
	m_cbGroup.SetCurSel(index);
	OnCbnSelchangeGroup();
}

