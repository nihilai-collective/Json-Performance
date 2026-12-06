
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3282.66 | 0.613891 | 3322.01ms | 108313 | 40 | 1.49264e+06 | 31467 | 0.00805011 | 0.753591 | 1(Win) | true |
| Jsonifier (two-stage) | 2795.97 | 0.692166 | 3812.57ms | 108313 | 160 | 1.04625e+07 | 36944.3 | 0.0479377 | 0.884852 | 2(Loss) | true |
| Glaze | 1861.01 | 0.2212 | 5990.18ms | 108313 | 40 | 602964 | 55504.9 | 0.0360458 | 1.32977 | 3(Loss) | true |
| simdjson (ondemand) | 658.744 | 0.159588 | 8233.71ms | 108313 | 640 | 4.00781e+07 | 156807 | 1.10171 | 3.75786 | 4(Loss) | true |
