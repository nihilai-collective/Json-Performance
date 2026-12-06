
----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1909.75 | 0.0571132 | 6637.44ms | 2090326 | 80 | 2.84341e+07 | 1.04385e+06 | 0.0160342 | 1.29636 | 1(Win) | true |
| Glaze | 1427.43 | 0.0536195 | 8947.39ms | 2090234 | 30 | 1.68208e+07 | 1.3965e+06 | 0.052132 | 1.73441 | 2(Loss) | true |
| simdjson (reflection) | 1259.98 | 0.0675598 | 10051.9ms | 2090326 | 160 | 1.8281e+08 | 1.58216e+06 | 0.058835 | 1.9649 | 3(Loss) | true |
