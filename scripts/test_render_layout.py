import json
import subprocess
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

SCRIPT = Path(__file__).with_name('render_layout.py')
NS = {'svg': 'http://www.w3.org/2000/svg'}


class RenderTest(unittest.TestCase):
    def test_reads_geometry_legends_and_colors(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = Path(tmp) / 'layout.json'
            output = Path(tmp) / 'preview.svg'
            source.write_text(json.dumps({'meta': {'backcolor': '#eeeeee'}, 'keys': [
                {'x': 3, 'y': 1, 'width': 1.25, 'height': 2,
                 'x2': -0.25, 'width2': 1.25, 'height2': 1,
                 'rotation_angle': 15, 'rotation_x': 3, 'rotation_y': 1,
                 'labels': ['&lt;', '', 'ā', '', 'Enter', '', 'Ins', '', '3,12'],
                 'textColor': ['#14578e', '', '#5b308c']},
                {'x': -2, 'y': 0, 'labels': ['Other']},
                {'x': 30, 'y': 0, 'ghost': True, 'labels': ['Hidden']},
            ]}), encoding='utf-8')
            subprocess.run([sys.executable, SCRIPT, source, '-o', output], check=True)
            svg = ET.parse(output).getroot()
            captions = {t.text: t for t in svg.findall('.//svg:text', NS)}
            self.assertEqual(set(captions), {'<', 'ā', 'Enter', 'Other', 'Ins', '3,12'})
            self.assertEqual(captions['ā'].get('fill'), '#5b308c')
            self.assertEqual(captions['Enter'].get('text-anchor'), 'middle')
            self.assertEqual(captions['<'].get('text-anchor'), 'start')
            self.assertGreater(float(captions['3,12'].attrib['y']), float(captions['Ins'].attrib['y']))
            self.assertLess(float(svg.attrib['viewBox'].split()[0]), 0)
            self.assertLess(float(svg.attrib['width']), 700)
            self.assertTrue(any('rotate(15' in g.get('transform', '') for g in svg.findall('.//svg:g', NS)))
            self.assertTrue(any(len(p.attrib['d'].split(' Q')) > 5 for p in svg.findall('.//svg:path', NS)))


if __name__ == '__main__':
    unittest.main()
