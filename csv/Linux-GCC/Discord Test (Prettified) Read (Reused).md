
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2599.23 | 0.0322326 | 4151.22ms | 83958 | 1280 | 126193 | 30804.8 | 0.0340233 | 1.95829 | 9.05562 | 1.61594 | 0.00337511 | 7.7978e-06 | 1.83313e-06 | 1(Win) | true |
| simdjson (ondemand) | 2172.15 | 0.110025 | 4805.24ms | 83958 | 160 | 263178 | 36861.4 | 0.172139 | 2.35594 | 9.63012 | 1.59919 | 0.00781976 | 9.82634e-06 | 1.48884e-06 | 2(Loss) | true |
