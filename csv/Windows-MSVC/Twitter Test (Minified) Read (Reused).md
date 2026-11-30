
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2286.02 | 0.0720885 | 5883.3ms | 466906 | 1280 | 2.52372e+07 | 194782 | 0.0334797 | 1.32937 | 1(Win) | true |
| Glaze | 1765.54 | 0.0460207 | 7360.21ms | 466906 | 1280 | 1.72433e+07 | 252205 | 0.0591388 | 1.72136 | 2(Loss) | true |
| Jsonifier (two-stage) | 1598.72 | 0.0607418 | 8057.26ms | 466906 | 320 | 9.15886e+06 | 278521 | 0.0797253 | 1.90095 | 3(Loss) | true |
| simdjson (ondemand) | 1272.93 | 0.108923 | 9673.55ms | 466906 | 1280 | 1.85825e+08 | 349805 | 0.179103 | 2.38753 | 4(Loss) | true |
