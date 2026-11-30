
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1510.78 | 0.0793249 | 843.522ms | 11812 | 2560 | 89557.9 | 7456.29 | 0.161619 | 2.00656 | 1(Win) | true |
| Jsonifier (two-stage) | 1262.87 | 0.135982 | 1019.79ms | 11812 | 30 | 4413.79 | 8920 | 0 | 2.40103 | 2(Loss) | true |
| Glaze | 1132 | 0.0790231 | 1099.59ms | 11812 | 1280 | 79154 | 9951.25 | 0.0737428 | 2.67872 | 3(Loss) | true |
| simdjson (ondemand) | 660.478 | 0.0853066 | 1809.85ms | 11812 | 4890 | 1.03515e+06 | 17055.5 | 0.193987 | 4.59563 | 4(Loss) | true |
