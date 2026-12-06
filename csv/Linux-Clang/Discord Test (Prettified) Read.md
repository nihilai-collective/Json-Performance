
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13692 | 0.0127068 | 1301.51ms | 83958 | 640 | 353.381 | 5847.86 | 0.0581606 | 0.378928 | 2.09561 | 0.133853 | 2.384e-05 | 2.02854e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 12669.7 | 0.020943 | 1344.73ms | 83958 | 4890 | 8565.99 | 6319.67 | 0.00445142 | 0.408855 | 1.9729 | 0.084852 | 2.36729e-05 | 1.68065e-06 | 2.43573e-07 | 2(Loss) | true |
