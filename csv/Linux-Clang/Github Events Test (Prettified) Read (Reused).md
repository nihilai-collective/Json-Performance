
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2832.01 | 0.453455 | 3206.11ms | 65103 | 320 | 3.16251e+06 | 21923.3 | 0.0319112 | 1.78445 | 5.9215 | 1.11675 | 0.00646288 | 5.12649e-05 | 2.98085e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2196.31 | 0.0970855 | 4182.32ms | 65103 | 4890 | 3.68328e+06 | 28268.9 | 0.140094 | 2.28672 | 7.90064 | 1.21296 | 0.00944826 | 8.49747e-05 | 3.27152e-05 | 2(Loss) | true |
| Glaze | 1910.21 | 0.068728 | 4666.43ms | 65103 | 4890 | 2.44014e+06 | 32502.7 | 0.128383 | 2.63307 | 9.04782 | 1.67645 | 0.018437 | 3.69055e-05 | 1.59634e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1344.59 | 0.120335 | 5954.75ms | 65103 | 2560 | 7.90398e+06 | 46175.5 | 0.0358354 | 3.72629 | 11.3612 | 1.90678 | 0.00901661 | 5.4799e-05 | 1.79823e-05 | 4(Loss) | true |
