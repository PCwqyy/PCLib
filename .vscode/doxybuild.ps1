doxygen
mkdir doc/api -Force
moxygen --classes --flavor github --html-anchors --output=doc/api/%s.md xml  
Remove-Item -Path xml -Force -Confirm
echo "-----Done!------"