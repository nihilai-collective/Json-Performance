
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2123.9 | 0.565399 | 6648.61ms | 466906 | 30 | 4.21522e+07 | 209650 | 0.0683212 | 1.16548 | 1(Win) | true |
| Jsonifier (two-stage) | 1515.35 | 0.269675 | 9038.32ms | 466906 | 80 | 5.02349e+07 | 293844 | 0.076088 | 1.63361 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1305.14 | 0.443346 | 9812.65ms | 466906 | 40 | 9.15139e+07 | 341170 | 0.0889889 | 1.89683 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1294.5 | 0.384938 | 9973.72ms | 466906 | 30 | 5.2597e+07 | 343977 | 0.0590776 | 1.91237 | 3(Tie) | true |
