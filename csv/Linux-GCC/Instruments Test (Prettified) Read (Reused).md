
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2757.3 | 0.0432325 | 7229.59ms | 183677 | 1280 | 965543 | 63528.8 | 0.0898084 | 1.84047 | 8.11448 | 1.50921 | 0.00191072 | 3.02841e-06 | 9.35746e-07 | 1(Win) | true |
| simdjson (ondemand) | 2547.39 | 0.0309592 | 7810.21ms | 183677 | 4890 | 2.21618e+06 | 68763.6 | 0.108643 | 1.9848 | 9.08807 | 1.37208 | 0.00412079 | 9.40679e-06 | 5.73159e-06 | 2(Loss) | true |
