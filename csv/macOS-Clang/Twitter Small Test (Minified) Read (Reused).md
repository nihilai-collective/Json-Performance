
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2882.16 | 0.0663982 | 113.793ms | 2889 | 640 | 257.841 | 955.939 | 0.15962 | 1(Win) | true |
| Jsonifier (two-stage) | 2154.35 | 0.189351 | 153.924ms | 2889 | 160 | 938.251 | 1278.89 | 0.426282 | 2(Loss) | true |
| Glaze | 2090.95 | 0.160569 | 164.672ms | 2889 | 160 | 716.225 | 1317.66 | 0.0805702 | 3(Loss) | true |
| simdjson (ondemand) | 905.118 | 0.0705424 | 318.16ms | 2889 | 4890 | 22547.3 | 3043.98 | 0.115057 | 4(Loss) | true |
