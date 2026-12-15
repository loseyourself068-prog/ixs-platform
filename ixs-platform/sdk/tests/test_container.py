import importlib.util, tempfile, pathlib, unittest, os
P=pathlib.Path(__file__).parents[1]/'tools'/'ixs_container.py'
s=importlib.util.spec_from_file_location('ixs_container',P); m=importlib.util.module_from_spec(s); s.loader.exec_module(m)
class ContainerTests(unittest.TestCase):
 def setUp(self): self.t=tempfile.TemporaryDirectory(); self.d=pathlib.Path(self.t.name); (self.d/'src').mkdir(); (self.d/'src'/'a.bin').write_bytes(b'A'*90000); (self.d/'src'/'b.bin').write_bytes(b'A'*90000+b'B')
 def tearDown(self): self.t.cleanup()
 def test_lufc_dedup_and_extract(self):
  p=self.d/'a.icz'; m.icz_pack(self.d/'src',p,'lufc'); doc=m.icz_verify(p); self.assertEqual(doc['mode'],'LUFC'); out=self.d/'out'; m.icz_extract(p,out); self.assertEqual((out/'a.bin').read_bytes(),(self.d/'src'/'a.bin').read_bytes())
 def test_ncom_lossless(self):
  p=self.d/'b.icz'; m.icz_pack(self.d/'src',p,'ncom'); m.icz_verify(p); out=self.d/'out2'; m.icz_extract(p,out); self.assertEqual((out/'b.bin').read_bytes(),(self.d/'src'/'b.bin').read_bytes())
 def test_path_traversal_rejected(self):
  with self.assertRaises(ValueError): m.safe_name('../evil')
 def test_corruption_rejected(self):
  p=self.d/'c.icz'; m.icz_pack(self.d/'src',p,'ncom'); b=bytearray(p.read_bytes()); b[-1]^=1; p.write_bytes(b)
  with self.assertRaises(ValueError): m.icz_verify(p)
 def test_iys_single_file(self):
  code=self.d/'main.bin'; code.write_bytes(b'CODE'); res=self.d/'r'; res.write_bytes(b'asset'); p=self.d/'app.iys'; m.iys_pack(p,'org.demo.app','Demo','1.0',code,'x86_64',[('assets/r.bin',res)],{'vendor':'demo'}); doc=m.iys_verify(p); self.assertEqual(doc['architectures'],['x86_64']); out=self.d/'res'; m.iys_extract_resources(p,out); self.assertEqual((out/'assets/r.bin').read_bytes(),b'asset')
 def test_iys_multi_arch(self):
  a=self.d/'a'; b=self.d/'b'; a.write_bytes(b'x86'); b.write_bytes(b'arm'); p=self.d/'multi.iys'; m.iys_pack_multi(p,'org.demo.multi','Multi','1.0',[('x86_64',a),('arm64',b)],[],{}); doc=m.iys_verify(p); self.assertEqual(doc['architectures'],['x86_64','arm64'])
 def test_iys_bad_arch_rejected(self):
  code=self.d/'m'; code.write_bytes(b'x')
  with self.assertRaises(ValueError): m.iys_pack(self.d/'x.iys','id','n','1',code,'unsupported',[],{})
if __name__=='__main__': unittest.main()
