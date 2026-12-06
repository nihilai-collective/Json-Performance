
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1414.01 | 0.0515046 | 1048.96ms | 4857 | 2560 | 7287.27 | 3275.79 | 0.0459363 | 3.67546 | 14.8143 | 2.75746 | 0.00170324 | 6.37772e-05 | 1.11791e-05 | 1(Win) | true |
| simdjson (ondemand) | 1307.49 | 0.0996024 | 1074.54ms | 4857 | 640 | 7968.52 | 3542.66 | 0.00965813 | 3.98091 | 15.5456 | 2.61767 | 0.00120831 | 3.60305e-05 | 3.86041e-06 | 2(Loss) | true |
