
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2451.48 | 0.260695 | 191.042ms | 4390 | 30 | 594.648 | 1707.8 | 0.185768 | 0.993789 | 1(Win) | true |
| Jsonifier (two-stage) | 1890.72 | 0.167522 | 246.092ms | 4390 | 4890 | 67286.3 | 2214.3 | 0.22302 | 1.29291 | 2(Loss) | true |
| Glaze | 1762.37 | 0.153923 | 261.857ms | 4390 | 40 | 534.815 | 2375.57 | 0.152124 | 1.38868 | 3(Loss) | true |
| simdjson (ondemand) | 1055.49 | 0.180821 | 421.363ms | 4390 | 40 | 2057.69 | 3966.53 | 0.232269 | 2.32859 | 4(Loss) | true |
