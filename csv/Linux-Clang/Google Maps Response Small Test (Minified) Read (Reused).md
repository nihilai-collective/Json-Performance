
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2399.4 | 0.0969463 | 196.157ms | 4390 | 30 | 85.8437 | 1744.87 | 0.213504 | 1.01666 | 1(Win) | true |
| Jsonifier (two-stage) | 2125.26 | 0.198827 | 217.393ms | 4390 | 4890 | 75017.9 | 1969.93 | 0.00901493 | 1.14963 | 2(Loss) | true |
| Glaze | 1774.17 | 0.133771 | 253.754ms | 4390 | 40 | 398.589 | 2359.78 | 0.0837645 | 1.3792 | 3(Loss) | true |
| simdjson (ondemand) | 1096.69 | 0.201697 | 398.5ms | 4390 | 1280 | 75887.6 | 3817.52 | 0.13213 | 2.24141 | 4(Loss) | true |
