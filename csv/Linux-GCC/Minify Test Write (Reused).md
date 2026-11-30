
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12949.3 | 0.0297743 | 4177.56ms | 466906 | 2560 | 268343 | 34386.1 | 0.00194032 | 0.392219 | 2.00934 | 0.0759169 | 6.56081e-06 | 0.000109489 | 5.12516e-06 | 1(Win) | true |
| simdjson (ondemand) | 9499.91 | 0.0284791 | 5406.94ms | 466906 | 2560 | 456156 | 46871.6 | 0.18803 | 0.5362 | 2.07055 | 0.0433279 | 7.82612e-05 | 0.000498346 | 7.99729e-06 | 2(Loss) | true |
| Glaze | 2451.83 | 0.108436 | 9624.29ms | 466906 | 1280 | 4.96401e+07 | 181610 | 0.161223 | 2.07618 | 8.7534 | 1.96118 | 0.00245048 | 0.000904599 | 7.03551e-05 | 3(Loss) | true |
