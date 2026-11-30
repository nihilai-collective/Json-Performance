
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1186.46 | 0.350734 | 164.097ms | 1691 | 2560 | 58179.9 | 1359.22 | 0.166408 | 2.03981 | 1(Win) | true |
| Jsonifier (two-stage) | 1080.51 | 0.23158 | 178.639ms | 1691 | 80 | 955.696 | 1492.5 | 0.505051 | 2.24117 | 2(Loss) | true |
| Jsonifier | 767.022 | 0.253476 | 152.025ms | 1691 | 80 | 2272.15 | 2102.5 | 0.118765 | 3.1737 | 3(Loss) | true |
| simdjson (ondemand) | 725.404 | 0.121835 | 252.415ms | 1691 | 320 | 2347.57 | 2223.12 | 0.140371 | 3.35787 | 4(Loss) | true |
