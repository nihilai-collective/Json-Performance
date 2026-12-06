
----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6370.16 | 0.0597407 | 8829.31ms | 2251027 | 1280 | 5.18814e+07 | 337001 | 0.0256452 | 0.796942 | 4.44422 | 0.704877 | 0.00209821 | 0.0746006 | 2.1105e-06 | 1(Win) | true |
| simdjson (ondemand) | 5519.17 | 0.0626838 | 5036.06ms | 2251027 | 640 | 3.80456e+07 | 388962 | 0.139535 | 0.915262 | 4.83627 | 0.690528 | 0.00196612 | 0.0743266 | 1.33967e-06 | 2(Loss) | true |
