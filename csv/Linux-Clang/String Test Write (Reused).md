
----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5238.06 | 0.308944 | 825.043ms | 4215 | 320 | 1798.72 | 767.409 | 0.162215 | 1.00713 | 4.41186 | 0.567734 | 0.000679864 | 4.74496e-05 | 2.15006e-05 | 1(Win) | true |
| Glaze | 2105.05 | 0.154087 | 945.124ms | 4215 | 1280 | 11081.8 | 1909.57 | 0.0313291 | 2.45485 | 10.3618 | 1.5108 | 0.00141385 | 6.76527e-05 | 2.16859e-05 | 2(Loss) | true |
