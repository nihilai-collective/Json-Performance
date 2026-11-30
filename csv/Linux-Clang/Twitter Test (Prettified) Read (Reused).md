
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2777.75 | 0.168939 | 6364.02ms | 631514 | 320 | 4.29329e+07 | 216815 | 0.0714111 | 0.891145 | 1(Win) | true |
| Jsonifier (two-stage) | 2397.69 | 0.243144 | 7219.9ms | 631514 | 80 | 2.984e+07 | 251183 | 0.304152 | 1.03244 | 2(Loss) | true |
| Glaze | 2186.26 | 0.0826223 | 7788.52ms | 631514 | 640 | 3.3154e+07 | 275474 | 0.30388 | 1.13229 | 3(Loss) | true |
| simdjson (ondemand) | 1238.46 | 0.210606 | 6495.04ms | 631514 | 80 | 8.39138e+07 | 486296 | 0.0840884 | 1.99893 | 4(Loss) | true |
