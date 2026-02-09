#! /bin/bash

for f in $( find ../include/parameters -type f ) ; do
	HDR=$( echo $f | sed -E -e 's#\.\./include/##' )
	DST=$( echo $HDR | sed -E -e 's#^parameters/##' -e 's#[.][hp]+$##' -e 's#[^a-zA-Z0-9]#_#g' )
	echo "$( printf "%-50s" $HDR )  --> $DST"
	echo > verify_hdr_$DST.cpp <<EOT
	
// verify the correct working of each individual 'interface' header file in the ./include/parameters/ directory:
// -->
// this source file should compile without errors and not produce any code.

#include<$HDR>

// ------------------------------ END ----------------------------------------

EOT
	
done
