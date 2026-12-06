
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9761.53 | 0.227929 | 4696.02ms | 466906 | 320 | 3.45917e+06 | 45615.4 | 0.891371 | 0.253471 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9752.84 | 0.223902 | 4642.02ms | 466906 | 160 | 1.67199e+06 | 45656.1 | 0.0182375 | 0.253696 | 1(Tie) | true |
| simdjson (ondemand) | 7586.04 | 0.242072 | 5890ms | 466906 | 1280 | 2.58421e+07 | 58696.8 | 0.108207 | 0.326183 | 3(Loss) | true |
| Glaze | 3414.01 | 0.0804686 | 6729.14ms | 466906 | 640 | 7.04958e+06 | 130426 | 0.302735 | 0.725061 | 4(Loss) | true |
