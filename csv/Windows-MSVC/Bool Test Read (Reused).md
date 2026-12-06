
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 608.544 | 0.464903 | 144.477ms | 905 | 4890 | 212591 | 1418.26 | 0.391254 | 3.9798 | 1(Win) | true |
| Glaze | 509.941 | 0.204214 | 175.665ms | 905 | 80 | 955.696 | 1692.5 | 0.147929 | 4.76834 | 2(Loss) | true |
| simdjson (ondemand) | 145.483 | 0.126422 | 614.868ms | 905 | 40 | 2250 | 5932.5 | 0.154755 | 16.8785 | 3(Loss) | true |
