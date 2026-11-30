
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2874.06 | 0.157448 | 187.25ms | 4857 | 320 | 2060.48 | 1611.66 | 0.206347 | 0.846576 | 1(Win) | true |
| Jsonifier (two-stage) | 2130.7 | 0.18175 | 243.379ms | 4857 | 30 | 468.34 | 2173.93 | 0.553508 | 1.14698 | 2(Loss) | true |
| Glaze | 1982.05 | 0.0873806 | 261.372ms | 4857 | 160 | 667.2 | 2336.97 | 0.416528 | 1.23444 | 3(Loss) | true |
| simdjson (ondemand) | 805.679 | 0.159659 | 597.843ms | 4857 | 4890 | 412011 | 5749.19 | 0.310234 | 3.05583 | 4(Loss) | true |
