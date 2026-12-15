import tempfile
import unittest
from pathlib import Path
from compare_trace import compare
class TraceTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        d=Path(self.temp.name)
        self.a,self.b=d/'a.xml',d/'b.xml'
        self.body='<log><level value="peep" seed="41"/><time value="7"/><Use actor="woody" key="book"/></log>'
        self.a.write_text(self.body,encoding='utf-16')
    def test_equivalent_encoding_and_attribute_order(self):
        self.b.write_text(self.body.replace('actor="woody" key="book"','key="book" actor="woody"'),encoding='utf-8')
        self.assertIsNone(compare(self.a,self.b))
    def test_event_difference(self):
        self.b.write_text(self.body.replace('key="book"','key="chair"'),encoding='utf-8')
        self.assertEqual(compare(self.a,self.b)[1],'7')
    def test_missing_event(self):
        self.b.write_text(self.body.replace('<Use actor="woody" key="book"/>',''),encoding='utf-8')
        self.assertIsNotNone(compare(self.a,self.b))
    def test_shortcut_missing_markers(self):
        self.b.write_text('<log/>',encoding='utf-8')
        with self.assertRaises(ValueError): compare(self.a,self.b)
    def test_reject_dtd(self):
        self.b.write_text('<!DOCTYPE log [<!ENTITY x "a">]>'+self.body,encoding='utf-8')
        with self.assertRaises(ValueError): compare(self.a,self.b)
if __name__=='__main__': unittest.main()
