
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 7392.82 | 0.0338402 | 6153.86ms | 466906 | 4890 | 2.03148e+06 | 60230.9 | 0.0161537 | 0.41096 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 7385.89 | 0.0555311 | 6164.43ms | 466906 | 2560 | 2.86923e+06 | 60287.5 | 0.00110151 | 0.411349 | 1(Tie) | true |
| simdjson (ondemand) | 4465.3 | 0.0335618 | 5161.18ms | 466906 | 1280 | 1.4337e+06 | 99719.1 | 0.0262525 | 0.680495 | 3(Loss) | true |
| Glaze | 3077.52 | 0.285549 | 7631.71ms | 466906 | 160 | 2.73112e+07 | 144687 | 0.285576 | 0.98737 | 4(Loss) | true |
