
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2462.35 | 0.288449 | 6862.96ms | 631514 | 30 | 1.49323e+07 | 244587 | 0.683758 | 1.00531 | 1(Win) | true |
| simdjson (reflection) | 2418.29 | 0.194357 | 7076.34ms | 631514 | 160 | 3.74862e+07 | 249043 | 0.207402 | 1.02359 | 2(Loss) | true |
| Jsonifier (two-stage) | 2206.96 | 0.148411 | 7726.85ms | 631514 | 320 | 5.24877e+07 | 272891 | 0.127004 | 1.12167 | 3(Loss) | true |
| Glaze | 1962.04 | 0.180943 | 8604.97ms | 631514 | 80 | 2.4679e+07 | 306956 | 0.076089 | 1.26169 | 4(Loss) | true |
| simdjson (ondemand) | 1430.93 | 0.175784 | 5754.86ms | 631514 | 30 | 1.64212e+07 | 420885 | 1.49396 | 1.73005 | 5(Loss) | true |
