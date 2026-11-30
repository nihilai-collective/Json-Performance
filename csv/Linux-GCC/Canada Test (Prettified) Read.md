
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1685.39 | 0.200641 | 9634.7ms | 5373214 | 40 | 1.48857e+09 | 3.04043e+06 | 0.0203722 | 1.46895 | 1(Win) | true |
| Jsonifier DID NOT CONVERGE | 1635.47 | 0.218245 | 9686.43ms | 5373214 | 30 | 1.40279e+09 | 3.13323e+06 | 3.11652 | 1.51372 | -(Loss) | false |
| simdjson (ondemand) | 1532.47 | 0.219712 | 5166.03ms | 5373214 | 40 | 2.15899e+09 | 3.3438e+06 | 0.667501 | 1.6155 | 3(Loss) | true |
| Glaze | 1506.18 | 0.321164 | 5207.4ms | 5373214 | 40 | 4.77564e+09 | 3.40219e+06 | 1.93607 | 1.64373 | 4(Loss) | true |
| simdjson (reflection) | 1493.58 | 0.121472 | 5201.28ms | 5373214 | 40 | 6.9474e+08 | 3.43088e+06 | 0.0649299 | 1.65759 | 5(Loss) | true |
