
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3172.58 | 0.152314 | 5676.54ms | 631514 | 80 | 6.68819e+06 | 189832 | 0.0120882 | 1(Win) | true |
| Jsonifier (two-stage) | 2756.08 | 0.111576 | 6324.95ms | 631514 | 160 | 9.51144e+06 | 218520 | 0.033967 | 2(Loss) | true |
| Glaze | 2295.32 | 0.103687 | 7592.88ms | 631514 | 320 | 2.36854e+07 | 262385 | 0.0772895 | 3(Loss) | true |
| simdjson (ondemand) | 1204.24 | 0.218563 | 6751.16ms | 631514 | 40 | 4.77917e+07 | 500115 | 0.254064 | 4(Loss) | true |
