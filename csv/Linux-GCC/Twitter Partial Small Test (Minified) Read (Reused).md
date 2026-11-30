
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 6269.98 | 0.110198 | 758.85ms | 2889 | 320 | 75.0346 | 439.422 | 0.195953 | 0.895612 | 3.63101 | 0.492904 | 0.000346141 | 1.62253e-05 | 3.24507e-06 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 6268.15 | 0.174351 | 760.749ms | 2889 | 80 | 46.9848 | 439.55 | 0.13669 | 0.896331 | 3.63101 | 0.492904 | 0.000346141 | 4.32676e-06 | 0 | 1(Tie) | true |
| simdjson (ondemand) | 5884.9 | 0.144475 | 760.624ms | 2889 | 160 | 73.2019 | 468.175 | 0.462422 | 0.976395 | 3.82381 | 0.400831 | 0.000982174 | 6.49013e-06 | 0 | 3(Loss) | true |
| simdjson (reflection) | 5636.59 | 0.233239 | 763.18ms | 2889 | 30 | 38.9931 | 488.8 | 0.0817661 | 0.986027 | 3.81343 | 0.407061 | 0.000369217 | 5.76901e-05 | 0 | 4(Loss) | true |
| Glaze | 3187.8 | 0.0657427 | 799.677ms | 2889 | 320 | 103.314 | 864.284 | 0.0966327 | 1.69238 | 7.17965 | 1.22603 | 0.000348304 | 1.18986e-05 | 0 | 5(Loss) | true |
