
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 8268.73 | 0.0970567 | 6140.25ms | 466906 | 1280 | 3.49657e+06 | 53850.6 | 0.0548135 | 0.605657 | 3.03831 | 0.415921 | 0.000966848 | 6.07389e-06 | 2.59688e-06 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 8257.24 | 0.0964258 | 6136.76ms | 466906 | 1280 | 3.46088e+06 | 53925.6 | 0.10715 | 0.605409 | 3.0372 | 0.415679 | 0.000961064 | 1.13329e-05 | 6.2362e-06 | 1(Tie) | true |
| simdjson (ondemand) | 6888.56 | 0.046952 | 7230.8ms | 466906 | 2560 | 2.35804e+06 | 64640 | 0.00176576 | 0.7303 | 3.47913 | 0.379256 | 0.000790122 | 1.69232e-05 | 6.05214e-06 | 3(Loss) | true |
| Glaze | 3410.18 | 0.0606945 | 7067.17ms | 466906 | 1280 | 8.03924e+06 | 130573 | 0.0987779 | 1.48051 | 5.74285 | 0.996691 | 0.00171966 | 2.62081e-05 | 1.84476e-05 | 4(Loss) | true |
