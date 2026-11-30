
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 7689.2 | 0.153122 | 6073.77ms | 466906 | 1280 | 1.00642e+07 | 57909.3 | 0.336809 | 0.321753 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 7675.52 | 0.700964 | 6010.48ms | 466906 | 40 | 6.61446e+06 | 58012.5 | 0.102094 | 0.322374 | 1(Tie) | true |
| simdjson (ondemand) | 3258.22 | 0.163521 | 7134.19ms | 466906 | 640 | 3.19613e+07 | 136662 | 0.0851055 | 0.759633 | 3(Loss) | true |
| Glaze | 2782.47 | 0.165356 | 8373.68ms | 466906 | 320 | 2.24072e+07 | 160029 | 0.746205 | 0.88962 | 4(Loss) | true |
