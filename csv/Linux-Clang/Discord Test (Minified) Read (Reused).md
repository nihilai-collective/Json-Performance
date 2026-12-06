
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1747.33 | 0.0215569 | 4147.05ms | 56369 | 2560 | 112601 | 30765.6 | 0.0950129 | 2.90063 | 13.2943 | 2.46153 | 0.00546794 | 8.41969e-06 | 2.52244e-06 | 1(Win) | true |
| simdjson (ondemand) | 1407.1 | 0.0564152 | 4921.51ms | 56369 | 640 | 297304 | 38204.4 | 0.0727216 | 3.61923 | 14.7151 | 2.3519 | 0.0140414 | 8.92556e-06 | 1.82946e-06 | 2(Loss) | true |
