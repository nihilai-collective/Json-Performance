
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2498.65 | 0.287618 | 5351.93ms | 466906 | 40 | 1.05085e+07 | 178207 | 0.598413 | 0.990687 | 1(Win) | true |
| Jsonifier (two-stage) | 2136.62 | 0.114911 | 6238.03ms | 466906 | 640 | 3.67037e+07 | 208402 | 0.719074 | 1.15864 | 2(Loss) | true |
| Glaze | 2009.12 | 0.244887 | 6364.96ms | 466906 | 30 | 8.83693e+06 | 221627 | 0.25177 | 1.23212 | 3(Loss) | true |
| simdjson (ondemand) | 967.7 | 0.156405 | 6127.08ms | 466906 | 40 | 2.07176e+07 | 460139 | 0.296545 | 2.55833 | 4(Loss) | true |
