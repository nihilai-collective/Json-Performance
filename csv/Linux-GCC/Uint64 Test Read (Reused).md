
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 987.447 | 0.253155 | 832.083ms | 1213 | 640 | 5629.22 | 1171.51 | 0.0498572 | 5.31263 | 28.4419 | 5.63067 | 0.00108976 | 9.91859e-05 | 1.15932e-05 | 1(Win) | true |
| simdjson (ondemand) | 380.541 | 0.0894072 | 1025.87ms | 1213 | 40 | 295.477 | 3039.9 | 0.00109652 | 13.4673 | 57.2597 | 11.4946 | 0.00542045 | 0.000247321 | 4.12201e-05 | 2(Loss) | true |
