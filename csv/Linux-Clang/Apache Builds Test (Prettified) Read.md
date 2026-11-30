
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1826.27 | 0.0172704 | 7256.41ms | 124597 | 2560 | 323244 | 65064.4 | 0.130761 | 2.76689 | 11.862 | 2.23297 | 0.00717931 | 1.52586e-05 | 9.86305e-06 | 1(Win) | true |
| simdjson (ondemand) | 1591.52 | 0.034229 | 8185.14ms | 124597 | 320 | 208992 | 74661.2 | 0.0201076 | 3.17576 | 12.9176 | 2.37038 | 0.0094669 | 1.88357e-05 | 1.41707e-05 | 2(Loss) | true |
