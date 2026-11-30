
----
### Apache Builds Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16215.7 | 0.080338 | 1298.1ms | 94653 | 30 | 600.01 | 5566.7 | 0.0101806 | 0.314165 | 1.28201 | 0.179139 | 6.58546e-05 | 1.76082e-06 | 0 | 1(Win) | true |
| simdjson (reflection) | 13775.5 | 0.101629 | 1402.82ms | 94653 | 160 | 7095.95 | 6552.78 | 0.0212651 | 0.369102 | 2.03222 | 0.294423 | 0.000148635 | 2.04695e-06 | 5.28245e-07 | 2(Loss) | true |
| Glaze | 9291.81 | 0.295089 | 1718.35ms | 94653 | 320 | 262982 | 9714.81 | 0.133798 | 0.54069 | 3.41879 | 0.557426 | 6.48091e-05 | 2.74027e-06 | 6.93322e-07 | 3(Loss) | true |
