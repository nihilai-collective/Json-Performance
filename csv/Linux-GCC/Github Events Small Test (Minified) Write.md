
----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8499.82 | 0.224947 | 738.778ms | 1996 | 40 | 10.1513 | 223.95 | 0.126677 | 0.714366 | 1.49549 | 0.243988 | 0.000501002 | 0 | 0 | 1(Win) | true |
| simdjson (reflection) | 6636.33 | 0.361387 | 745.749ms | 1996 | 1280 | 1375.37 | 286.835 | 0.301148 | 0.880567 | 1.86723 | 0.271042 | 0.000501785 | 6.45823e-05 | 3.40525e-05 | 2(Loss) | true |
| Glaze | 4924.66 | 0.565264 | 755.717ms | 1996 | 2560 | 12221.1 | 386.531 | 0.678332 | 1.14742 | 3.54108 | 0.588177 | 0.000503742 | 8.31742e-05 | 3.20954e-05 | 3(Loss) | true |
