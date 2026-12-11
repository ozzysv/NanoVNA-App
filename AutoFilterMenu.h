#ifndef AutoFilterMenuH
#define AutoFilterMenuH
#include "Settings.h"
#include <Vcl.Menus.hpp>
#include <Vcl.Dialogs.hpp>
#include <System.SysUtils.hpp>
// Create the submenu at runtime; leave VCL designer resources untouched.
static TMenuItem *afGetRoot(TPopupMenu *popup, TMenuItem *after)
{
 TMenuItem *items=popup->Items;
 for(int i=0;i<items->Count;++i) {
  if(items->Items[i]->Name=="AutoFilterRuntimeMenu") return items->Items[i];
 }
 TMenuItem *root=new TMenuItem(popup);
 root->Name="AutoFilterRuntimeMenu";
 root->Caption="Auto filter analysis (S21)";
 int index=items->Count;
 for(int i=0;i<items->Count;++i) if(items->Items[i]==after) {index=i+1; break;}
 items->Insert(index,root);
 return root;
}
static void afAdd(TMenuItem *parent, const String &caption, int tag, TNotifyEvent handler, bool checked)
{
 TMenuItem *item=new TMenuItem(parent); item->Caption=caption; item->Tag=tag; item->OnClick=handler; item->Checked=checked; parent->Add(item);
}
static void afPopulate(TMenuItem *root, TNotifyEvent handler)
{
 if(root->Count==0) {
  afAdd(root,"Off",0,handler,false); afAdd(root,"BPF",1,handler,false); afAdd(root,"LPF",2,handler,false); afAdd(root,"HPF",3,handler,false); afAdd(root,"BSF",4,handler,false);
  afAdd(root,"-",-1,NULL,false);
  const int levels[]={3,6,10,20,40};
  for(int i=0;i<5;++i) { String s; s.printf(L"-%d dB",levels[i]); afAdd(root,s,100+levels[i],handler,false); }
  afAdd(root,"Custom level...",199,handler,false); afAdd(root,"-",-1,NULL,false);
  afAdd(root,"Relative to peak",200,handler,false); afAdd(root,"Absolute level",201,handler,false); afAdd(root,"-",-1,NULL,false);
  afAdd(root,"Source: first enabled",299,handler,false); afAdd(root,"Source: Live",300,handler,false);
  for(int i=1;i<5;++i) {String s; s.printf(L"Source: m%d",i); afAdd(root,s,300+i,handler,false);}
 }
 for(int i=0;i<root->Count;++i) {
  TMenuItem *a=root->Items[i]; int t=a->Tag;
  a->Checked=(t>=0 && t<=4 && t==settings.autoFilterMode) ||
   (t>=103 && t<=140 && (t-100)*1000==settings.autoFilterLevelMilli) ||
   (t==200 && settings.autoFilterRelative) || (t==201 && !settings.autoFilterRelative) ||
   (t>=299 && t<=304 && t-300==settings.autoFilterMem);
  if(t==199) { String s; s.printf(L"Custom level... (%.3g dB)",settings.autoFilterLevelMilli/1000.0); a->Caption=s; }
 }
}
static void afAction(TObject *sender)
{
 TMenuItem *item=dynamic_cast<TMenuItem*>(sender); if(!item) return; int t=item->Tag;
 if(t>=0 && t<=4) settings.autoFilterMode=t;
 else if(t>=103 && t<=140) settings.autoFilterLevelMilli=(t-100)*1000;
 else if(t==199) { String s=FloatToStr(settings.autoFilterLevelMilli/1000.0); double v;
  if(InputQuery("Auto filter analysis","Cutoff depth in dB (positive, 0.1 to 120)",s)) {
   if(TryStrToFloat(s,v) && v>=0.1 && v<=120) settings.autoFilterLevelMilli=(int)(v*1000+0.5);
   else ShowMessage("Invalid cutoff depth (0.1 to 120 dB).");
  }
 } else if(t==200 || t==201) settings.autoFilterRelative=(t==200);
 else if(t>=299 && t<=304) settings.autoFilterMem=t-300;
}
#endif
