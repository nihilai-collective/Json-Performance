
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3201.62 | 0.0417888 | 1133.46ms | 11812 | 2560 | 5534.36 | 3518.47 | 0.0027534 | 1.59237 | 8.61251 | 1.40019 | 0.000676682 | 1.4154e-05 | 1.71965e-06 | 1(Win) | true |
| Glaze | 2186.07 | 0.0842606 | 1296.67ms | 11812 | 320 | 6032.81 | 5153 | 0.0470984 | 2.32881 | 12.0633 | 2.38393 | 0.000781779 | 1.69319e-05 | 5.29123e-07 | 2(Loss) | true |
| Jsonifier (two-stage) | 1902.52 | 0.164712 | 1380.11ms | 11812 | 30 | 2853.38 | 5921 | 0.095613 | 2.67644 | 13.1897 | 2.03886 | 0.0067756 | 7.90157e-05 | 4.51518e-05 | 3(Loss) | true |
| simdjson (reflection) | 1658.25 | 0.0310483 | 1468.44ms | 11812 | 2560 | 11388.5 | 6793.21 | 0.0442273 | 3.06533 | 12.2699 | 1.90984 | 0.00458895 | 2.18263e-05 | 3.17474e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1273 | 0.0455089 | 1677.35ms | 11812 | 640 | 10379.2 | 8849 | 0.0431555 | 3.98862 | 16.4583 | 2.90569 | 0.00636654 | 2.22232e-05 | 2.24877e-06 | 5(Loss) | true |
