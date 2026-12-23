package Devel::LineCov;
# Minimal line coverage for compare.py --cover: appends "file line" of every executed
# line to $ENV{C2NU_COVER}, and once the list of lines that can be executed ("file line 0")
package DB;
our %seen;
sub DB { my (undef, $f, $l) = caller; $seen{"$f $l"} = 1; }
END {
    local ($?, $!);
    if (open my $o, '>>', $ENV{C2NU_COVER}) {
        print $o "$_ 1\n" foreach keys %seen;
        no strict 'refs'; no warnings;
        my $f = $0;
        my $src = \@{"main::_<$f"};
        foreach (1 .. $#$src) { print $o "$f $_ 0\n" if $src->[$_] != 0; }
        close $o;
    }
}
1;
