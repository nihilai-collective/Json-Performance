
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15905.1 | 0.0272602 | 1463.7ms | 124597 | 2560 | 10617.9 | 7470.86 | 0.0181258 | 0.324242 | 1.68016 | 0.0881242 | 2.27295e-05 | 1.51112e-06 | 3.54267e-07 | 1(Win) | true |
| simdjson (stage-1) | 14710.1 | 0.0365582 | 1525.21ms | 124597 | 40 | 348.831 | 8077.8 | 0.0516083 | 0.352224 | 1.8435 | 0.0692473 | 7.02264e-05 | 8.02588e-07 | 0 | 2(Loss) | true |
