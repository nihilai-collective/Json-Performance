
----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5424.61 | 0.0886579 | 5400.38ms | 1151920 | 640 | 2.06311e+07 | 202514 | 0.14847 | 0.946548 | 4.84658 | 0.827269 | 0.0013486 | 0.00729409 | 1.49953e-05 | 1(Win) | true |
| simdjson (ondemand) | 5410.31 | 0.0887381 | 5358.07ms | 1151920 | 640 | 2.07779e+07 | 203049 | 0.0732565 | 0.936139 | 5.08187 | 0.784213 | 0.00181175 | 0.00798372 | 2.79777e-05 | 2(Loss) | true |
