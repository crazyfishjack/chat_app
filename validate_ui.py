import xml.etree.ElementTree as ET

# 验证XML文件
try:
    tree = ET.parse('ui/main_window.ui')
    root = tree.getroot()
    print('✓ XML文件格式正确，没有标签不匹配的问题！')
    
    # 检查主要标签是否存在
    if root.tag == 'ui':
        print('✓ 根标签正确')
    
    main_window = root.find('widget')
    if main_window is not None and main_window.attrib.get('class') == 'QMainWindow':
        print('✓ 主窗口标签正确')
    
    # 检查修复后的spacer标签
    spacers = root.findall('.//spacer')
    if spacers:
        print(f'✓ 找到 {len(spacers)} 个正确的spacer标签')
    
except ET.ParseError as e:
    print(f'✗ XML文件解析错误: {e}')
except Exception as e:
    print(f'✗ 发生其他错误: {e}')
