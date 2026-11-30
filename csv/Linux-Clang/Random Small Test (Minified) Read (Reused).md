
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2593.62 | 0.228296 | 235.932ms | 5094 | 2560 | 46810.2 | 1873.06 | 0.126206 | 0.940596 | 1(Win) | true |
| Jsonifier (two-stage) | 1765.59 | 0.811891 | 305.043ms | 5094 | 40 | 19961.5 | 2751.5 | 0.123722 | 1.3874 | 2(Loss) | true |
| Glaze | 1469.47 | 0.330031 | 377.958ms | 5094 | 2560 | 304752 | 3305.97 | 0.0583476 | 1.67098 | 3(Loss) | true |
| simdjson (ondemand) | 964.891 | 0.142259 | 550.229ms | 5094 | 4890 | 250859 | 5034.78 | 0.367805 | 2.55077 | 4(Loss) | true |
