
----
### Discord Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 942.394 | 0.077805 | 1405.03ms | 6701 | 640 | 17816 | 6781.21 | 0.0817769 | 5.49645 | 23.0372 | 4.63483 | 0.00502024 | 2.63487e-05 | 2.79809e-06 | 1(Win) | true |
| simdjson (ondemand) | 306.255 | 0.0478793 | 2803.19ms | 6701 | 1280 | 127767 | 20866.9 | 0.213555 | 16.6704 | 84.0878 | 16.1585 | 0.0314691 | 4.85002e-05 | 1.48066e-05 | 2(Loss) | true |
