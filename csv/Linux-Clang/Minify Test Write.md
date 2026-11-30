
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25586.6 | 0.122905 | 1754.47ms | 466906 | 2560 | 1.17114e+06 | 17402.7 | 0.425395 | 0.0966029 | 1(Win) | true |
| simdjson (ondemand) | 22754.4 | 0.171527 | 1963.4ms | 466906 | 2560 | 2.88427e+06 | 19568.8 | 0.157035 | 0.10865 | 2(Loss) | true |
| Glaze | 2544.94 | 0.144149 | 8927.24ms | 466906 | 640 | 4.07107e+07 | 174966 | 0.0211631 | 0.972667 | 3(Loss) | true |
