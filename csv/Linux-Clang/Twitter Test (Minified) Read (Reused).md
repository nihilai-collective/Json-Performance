
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2535.59 | 0.245842 | 5435.71ms | 466906 | 320 | 5.96436e+07 | 175610 | 0.0669145 | 1.97887 | 5.68978 | 1.0287 | 0.00779611 | 0.00194046 | 3.67646e-05 | 1(Win) | true |
| Glaze | 2309.31 | 0.132282 | 5789.73ms | 466906 | 640 | 4.1637e+07 | 192818 | 0.151838 | 2.17408 | 8.57406 | 1.45943 | 0.00983049 | 0.0015546 | 6.00864e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1927.85 | 0.117855 | 6923.56ms | 466906 | 1280 | 9.48461e+07 | 230971 | 0.897855 | 2.61011 | 8.15077 | 1.22821 | 0.0162624 | 0.00533167 | 7.65244e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1036.86 | 0.103147 | 5914.02ms | 466906 | 640 | 1.25578e+08 | 429448 | 0.173433 | 4.81106 | 17.2834 | 2.8421 | 0.00982637 | 0.0102005 | 0.000109243 | 4(Loss) | true |
