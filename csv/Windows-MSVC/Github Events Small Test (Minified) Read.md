
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1211.53 | 0.226922 | 137.201ms | 1691 | 640 | 5839.18 | 1331.09 | 0.294325 | 2.47857 | 1(Win) | true |
| Jsonifier (two-stage) | 987.53 | 0.121319 | 165.914ms | 1691 | 4890 | 19193.3 | 1633.03 | 0.0107188 | 3.04371 | 2(Loss) | true |
| Glaze | 948.625 | 0.398861 | 135.97ms | 1691 | 30 | 1379.31 | 1700 | 0.195695 | 3.14784 | 3(Loss) | true |
| simdjson (ondemand) | 785.707 | 0.167194 | 208.346ms | 1691 | 640 | 7536.78 | 2052.5 | 0.0456969 | 3.82999 | 4(Loss) | true |
