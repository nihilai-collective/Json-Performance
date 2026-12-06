
----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4541.79 | 0.0593485 | 745.018ms | 1691 | 640 | 28.4205 | 355.072 | 0.0316737 | 1.26366 | 4.47191 | 0.713779 | 0.00118088 | 4.25044e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3981.77 | 0.0507526 | 748.938ms | 1691 | 2560 | 108.166 | 405.011 | 0.235016 | 1.41997 | 5.1094 | 0.71437 | 0.000665518 | 5.28995e-05 | 7.39208e-06 | 2(Loss) | true |
