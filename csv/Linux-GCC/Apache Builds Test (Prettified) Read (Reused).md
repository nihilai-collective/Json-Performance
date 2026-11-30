
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3287.99 | 0.226572 | 5602.98ms | 124597 | 30 | 201136 | 36139.1 | 0.0646158 | 1.53692 | 7.58063 | 1.36363 | 0.00464431 | 3.21035e-06 | 1.60518e-06 | 1(Win) | true |
| simdjson (ondemand) | 2492.84 | 0.048189 | 6728.95ms | 124597 | 640 | 337678 | 47666.5 | 0.0413951 | 1.99591 | 8.42167 | 1.55194 | 0.00555774 | 1.40578e-05 | 1.07221e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2437.99 | 0.0216754 | 6934.93ms | 124597 | 4890 | 545753 | 48738.9 | 0.0328768 | 2.0452 | 10.1172 | 1.63042 | 0.00725728 | 8.11286e-06 | 5.19794e-06 | 3(Loss) | true |
| simdjson (reflection) | 2276.77 | 0.0292948 | 7230.43ms | 124597 | 2560 | 598410 | 52190.3 | 0.0602539 | 2.19456 | 8.79951 | 1.45988 | 0.00332086 | 1.43337e-05 | 1.09635e-05 | 4(Loss) | true |
| Glaze | 2230.05 | 0.0209759 | 7338.14ms | 124597 | 4890 | 610854 | 53283.6 | 0.0322122 | 2.25241 | 10.9166 | 2.08995 | 0.00875664 | 9.49482e-06 | 5.70182e-06 | 5(Loss) | true |
