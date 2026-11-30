
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25889.9 | 0.221978 | 1725.59ms | 466906 | 1280 | 1.86565e+06 | 17198.9 | 0.680304 | 0.0954745 | 1(Win) | true |
| simdjson (ondemand) | 17212.7 | 0.229456 | 2600.2ms | 466906 | 320 | 1.12748e+06 | 25869 | 0.494804 | 0.143679 | 2(Loss) | true |
| Glaze | 2506.38 | 0.0874189 | 9247.83ms | 466906 | 320 | 7.71838e+06 | 177657 | 0.319337 | 0.987598 | 3(Loss) | true |
