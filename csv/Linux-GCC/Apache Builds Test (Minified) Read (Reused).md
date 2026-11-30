
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2191.91 | 0.146281 | 5398.55ms | 94653 | 1280 | 4.64528e+06 | 41182.5 | 0.281191 | 1.12877 | 1(Win) | true |
| Glaze | 1942.45 | 0.0494018 | 5824.01ms | 94653 | 4890 | 2.57729e+06 | 46471.2 | 0.440258 | 1.27383 | 2(Loss) | true |
| Jsonifier (two-stage) | 1843.47 | 0.209055 | 6146.63ms | 94653 | 320 | 3.35326e+06 | 48966.3 | 0.0255404 | 1.34224 | 3(Loss) | true |
| simdjson (ondemand) | 1675.15 | 0.0816054 | 6623.14ms | 94653 | 2560 | 4.95037e+06 | 53886.5 | 0.0220402 | 1.4772 | 4(Loss) | true |
| simdjson (reflection) | 1634.94 | 0.399066 | 6682.78ms | 94653 | 160 | 7.76741e+06 | 55212 | 0.077999 | 1.51352 | 5(Loss) | true |
