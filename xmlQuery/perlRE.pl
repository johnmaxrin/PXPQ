#!/usr/bin/perl
use strict;
use warnings;
use threads;
use Time::HiRes qw(time);
use Thread::Queue;

my @patterns = ("a.*", "^b.*", "[0-9]+", "hello", "c+d+");
my @texts = ("aaaaaaaa", "bcdxyz", "123456", "hello world", "ccddee");

my $num_threads = 10;
my $iterations = 10000000;

sub regexapi {
    my ($pattern, $text) = @_;
    return $text =~ /$pattern/;
}

sub worker {
    my ($thread_id, $queue) = @_;
    my $count = 0;
    for (my $i = 0; $i < $iterations; $i++) {
        my $pattern = $patterns[$i % @patterns];
        my $text = $texts[$i % @texts];
        $count++ if regexapi($pattern, $text);
    }
    $queue->enqueue($count);
}

sub main {
    my $start = time();
    my $queue = Thread::Queue->new();
    my @threads;
    for my $i (0 .. $num_threads - 1) {
        push @threads, threads->create(\&worker, $i, $queue);
    }
    $_->join() for @threads;
    my $end = time();
    print "Time taken: ", ($end - $start), " seconds\n";
}

main();


