
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3177.32 | 0.0772769 | 169.842ms | 4857 | 30 | 38.0747 | 1457.83 | 0.0434246 | 0.765823 | 1(Win) | true |
| Jsonifier (two-stage) | 2231.44 | 0.185287 | 230.999ms | 4857 | 4890 | 72337.6 | 2075.79 | 0.0483244 | 1.09523 | 2(Loss) | true |
| Glaze | 2197.21 | 0.0873874 | 238.062ms | 4857 | 40 | 135.753 | 2108.12 | 0.0945651 | 1.11302 | 3(Loss) | true |
| simdjson (ondemand) | 882.47 | 0.161088 | 559.827ms | 4857 | 30 | 2144.78 | 5248.9 | 0.44396 | 2.79039 | 4(Loss) | true |
