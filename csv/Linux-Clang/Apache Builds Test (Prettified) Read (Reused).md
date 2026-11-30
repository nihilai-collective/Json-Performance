
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2677.13 | 0.243641 | 5786.54ms | 124597 | 1280 | 1.49688e+07 | 44385.1 | 0.155137 | 0.924235 | 1(Win) | true |
| Jsonifier (two-stage) | 2349.63 | 0.151119 | 6401.96ms | 124597 | 320 | 1.86898e+06 | 50571.8 | 0.157485 | 1.0531 | 2(Loss) | true |
| Glaze | 2072.91 | 0.564744 | 6921.69ms | 124597 | 80 | 8.38393e+06 | 57322.8 | 0.374533 | 1.19376 | 3(Loss) | true |
| simdjson (ondemand) | 1708.78 | 0.235236 | 8182.71ms | 124597 | 80 | 2.14064e+06 | 69538 | 0.0848278 | 1.44825 | 4(Loss) | true |
