
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2166.39 | 0.777126 | 5410.6ms | 7351818 | 80 | 5.06043e+10 | 3.23636e+06 | 0.968417 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2030.03 | 1.82977 | 5685.88ms | 7351818 | 30 | 1.19811e+11 | 3.45376e+06 | 2.64826 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1950.29 | 1.76921 | 5871.26ms | 7351818 | 30 | 1.21358e+11 | 3.59497e+06 | 3.78523 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1704.54 | 0.529126 | 6810.01ms | 7351818 | 80 | 3.7895e+10 | 4.11327e+06 | 0.118391 | 4(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1696.75 | 1.1686 | 6933.09ms | 7351818 | 40 | 9.32717e+10 | 4.13217e+06 | 1.30804 | 4(Tie) | true |
