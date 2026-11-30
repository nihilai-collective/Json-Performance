
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2940.94 | 0.111112 | 3716.46ms | 108313 | 1280 | 1.94949e+06 | 35123.2 | 0.0252396 | 0.841079 | 1(Win) | true |
| Jsonifier (two-stage) | 2559.26 | 0.234402 | 4187.78ms | 108313 | 640 | 5.7284e+06 | 40361.3 | 0.198455 | 0.966682 | 2(Loss) | true |
| Glaze | 1676.54 | 0.211235 | 6363.97ms | 108313 | 160 | 2.71009e+06 | 61612.1 | 0.043479 | 1.47605 | 3(Loss) | true |
| simdjson (ondemand) | 622.104 | 0.189954 | 8622.77ms | 108313 | 160 | 1.59168e+07 | 166042 | 0.0596631 | 3.97898 | 4(Loss) | true |
