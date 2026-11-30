
----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16280.2 | 0.290823 | 32.8558ms | 5094 | 30 | 22.5931 | 298.4 | 0.122727 | 0.138457 | 1(Win) | true |
| simdjson (reflection) | 11538.9 | 0.118347 | 45.1842ms | 5094 | 80 | 19.8606 | 421.012 | 0.157607 | 0.19988 | 2(Loss) | true |
| Glaze | 4061.84 | 0.0582605 | 123.964ms | 5094 | 160 | 77.6854 | 1196.01 | 0.016725 | 0.595527 | 3(Loss) | true |
