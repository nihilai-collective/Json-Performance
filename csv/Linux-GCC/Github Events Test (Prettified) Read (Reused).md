
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1899.41 | 0.029774 | 4568.77ms | 65103 | 2560 | 242480 | 32687.5 | 0.0923187 | 2.6691 | 9.82096 | 1.80949 | 0.00858678 | 3.37746e-05 | 2.30164e-05 | 1(Win) | true |
| simdjson (ondemand) | 1497.83 | 0.0293688 | 5430.16ms | 65103 | 2560 | 379394 | 41451.3 | 0.0239212 | 3.38535 | 12.9952 | 2.45989 | 0.0133921 | 2.17384e-05 | 1.33082e-05 | 2(Loss) | true |
