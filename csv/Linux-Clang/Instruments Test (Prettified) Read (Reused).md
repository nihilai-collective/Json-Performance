
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2563.5 | 0.132813 | 7753.34ms | 183677 | 30 | 247085 | 68331.7 | 0.0120505 | 1.97148 | 8.9919 | 1.61133 | 0.00200805 | 5.48064e-05 | 5.09953e-05 | 1(Win) | true |
| simdjson (ondemand) | 2486.96 | 0.0187356 | 7959.07ms | 183677 | 4890 | 851560 | 70434.5 | 0.0788085 | 2.03268 | 9.75917 | 1.36172 | 0.00331949 | 8.04738e-06 | 4.69059e-06 | 2(Loss) | true |
