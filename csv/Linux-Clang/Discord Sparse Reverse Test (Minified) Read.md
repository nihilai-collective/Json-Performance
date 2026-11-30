
----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1892.03 | 0.111318 | 3659.72ms | 56369 | 80 | 80028.8 | 28412.7 | 0.0348314 | 2.67169 | 13.0441 | 2.4969 | 0.00415077 | 1.39704e-05 | 6.20909e-06 | 1(Win) | true |
| simdjson (ondemand) | 1329.45 | 0.0859704 | 4786.17ms | 56369 | 320 | 386712 | 40436.1 | 0.362288 | 3.80129 | 17.4477 | 2.89306 | 0.0103805 | 2.37276e-05 | 1.68532e-05 | 2(Loss) | true |
